#pragma once
#include "BinaryReader.hpp"
#include "Packet.hpp"
#include <condition_variable>
#include <mutex>
#include <queue>

// Holds packets read by the room session's listener thread that aren't
// live BROADCAST_MESSAGE pushes, so the main thread can still receive
// request/response replies (e.g. message history) while the listener
// thread is concurrently reading the same socket.
class RoomPacketQueue
{
    std::queue<Packet> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_closed = false;

public:
    void Push(Packet packet)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(std::move(packet));
        m_cv.notify_one();
    }

    void Close()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_closed = true;
        m_cv.notify_all();
    }

    template <typename T>
    bool Receive(uint16_t expectedPacketType, T &response)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return !m_queue.empty() || m_closed; });

        if (m_queue.empty())
        {
            return false;
        }

        Packet packet = std::move(m_queue.front());
        m_queue.pop();
        lock.unlock();

        if (packet.header.payloadType != expectedPacketType)
        {
            return false;
        }

        BinaryReader reader(packet.payload);
        response = T::Deserialize(reader);
        return true;
    }
};
