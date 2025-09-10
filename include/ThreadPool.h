#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>
#include <stdexcept>
#include "export.h"

class SCANNER_CORE_API ThreadPool {
public:
    explicit ThreadPool(size_t threads = 0);
    ~ThreadPool();

    template <class F, class... Args>
    auto enqueue(F&& f, Args&&... args) -> std::future<typename std::invoke_result_t<F, Args...>>;

    size_t getTaskCount() const;
    size_t getThreadCount() const;
    bool is_active() const;

    void stop();
    void waitAll();

private:

    void workerFunc();

    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    mutable std::mutex mtx;

    std::atomic_bool stop_a = false;
    std::atomic<size_t> active_tasks = 0;
    std::condition_variable cv;
    std::condition_variable complete;

};

template<class F, class ...Args>
inline auto ThreadPool::enqueue(F&& f, Args && ...args) -> std::future<typename std::invoke_result_t<F, Args ...>>
{
    using r_type = std::invoke_result_t<F, Args...>;

    auto task = std::make_shared<std::packaged_task<r_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );

    std::future<r_type> result = task->get_future();

    {
        std::unique_lock lock(mtx);


        if (stop_a) {
            throw std::runtime_error("Cannot enqueue on stopped ThreadPool");
        }


        tasks.emplace([task]() { (*task)(); });
    }

    cv.notify_one();

    return result;
}