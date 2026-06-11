#pragma once
#include "ThreadPool.hpp"
#include ""

CThreadPool::CThreadPool(int noOfThreads) : m_noOfThreads(noOfThreads), m_running(false)
{
}

void CThreadPool::Start()
{
    m_running = true;
    for(int i = 0; i < m_noOfThreads; ++i)
    {
        m_workers.emplace_back(&CThreadPool::WorkerLoop, this);
    }
}

void CThreadPool::WorkerLoop()
{
    while(true)
    {
        Job job;
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_cv.wait(lock, [this]
            {
                return !m_workers.empty() || !m_running;
            });

            if(!m_running && m_jobs.empty())
            {
                return;
            }

            job = m_jobs.front();
            m_jobs.pop();
            // call dispathcer;

        }
    }
}

void CThreadPool::Stop()
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_running = false;
    }

    m_cv.notify_all();

    for(std::vector<std::thread>&worker : m_workers)
    {
        if(worker.joinable())
        {
            worker.join();
        }
    }

    m_workers.clear();
}

void CThreadPool::Submit(Job job)
{
    {
        std::lock_guard<mutex> lock(m_mutex);
        m_jobs.push(job);
    }

    m_cv.notify_one();
}