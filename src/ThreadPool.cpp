#include "../include/ThreadPool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t threads)
{
    if (threads == 0) threads = 4;

    for (int i = 0; i < threads; i++) {
        workers.emplace_back([this] {
            workerFunc();
        });
    }
}

ThreadPool::~ThreadPool()
{
    stop();
}

size_t ThreadPool::getTaskCount() const
{
    std::lock_guard lock(mtx);
    return tasks.size() + active_tasks;
}

size_t ThreadPool::getThreadCount() const
{
    return workers.size();
}

bool ThreadPool::is_active() const
{
    return !stop_a;
}

void ThreadPool::stop()
{
    {
        std::unique_lock lock(mtx);
        stop_a = true;
    }

    cv.notify_all();

    for (auto& worker : workers) {
        if (worker.joinable())
            worker.join();
    }

    workers.clear();
}

void ThreadPool::waitAll()
{
    std::unique_lock lock(mtx);

    complete.wait(lock, [this] {
        return tasks.empty() && active_tasks == 0;
    });
}

void ThreadPool::workerFunc()
{
    while (true) {

        std::function<void()> task;
        {
            std::unique_lock lock(mtx);

            cv.wait(lock, [this] {
                return stop_a || !tasks.empty();
            });

            if (stop_a && tasks.empty()) return;

            task = std::move(tasks.front());
            tasks.pop();
            active_tasks++;
        }

        try {
            task();
        }
        catch (std::exception& ex) {
            std::cerr << "Error: " << ex.what() << std::endl;
        }

        {
            std::lock_guard lock(mtx);
            active_tasks--;

            if (active_tasks == 0 && tasks.empty())
                complete.notify_all();
        }
    }
}


