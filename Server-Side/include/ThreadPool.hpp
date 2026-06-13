#pragma once
#include "Job.hpp"
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

class CThreadPool
{
private:
    int m_noOfThreads;
    bool m_running;
    std::vector<std::thread> m_workers;
    std::queue<Job> m_jobs;
    std::mutex m_mutex;
    std::condition_variable m_cv;

public:
    CThreadPool(int noOfThreads);
    void Start();
    void Stop();
    void Submit(Job job);
    void WorkerLoop();
};