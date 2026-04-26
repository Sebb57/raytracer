/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** ThreadPool.hhp
*/

#ifndef THREADPOOL_HHP_
    #define THREADPOOL_HHP_

#include <memory>
#include <vector>
#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <stdexcept>

class ThreadPool {
public:
    // // Constructor to creates a thread pool with given
    // number of threads
    ThreadPool(size_t num_threads = std::thread::hardware_concurrency())
    {
        if (num_threads == 0) {
            num_threads = 1;
        }

        // Creating worker threads
        for (size_t i = 0; i < num_threads; ++i) {
            _threads.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    // The reason for putting the below code
                    // here is to unlock the queue before
                    // executing the task so that other
                    // threads can perform enqueue tasks
                    {
                        // Locking the queue so that data
                        // can be shared safely
                        std::unique_lock<std::mutex> lock(_queueMutex);

                        // Waiting until there is a task to
                        // execute or the pool is stopped
                        _cv.wait(lock, [this] {
                            return !_tasks.empty() || _stop;
                        });

                        // exit the thread in case the pool
                        // is stopped and there are no tasks
                        if (_stop && _tasks.empty()) {
                            return;
                        }

                        // Get the next task from the queue
                        task = std::move(_tasks.front());
                        _tasks.pop();
                    }

                    task();

                    bool finished = false;
                    {
                        std::unique_lock<std::mutex> lock(_queueMutex);
                        _pending_tasks--;
                        finished = _pending_tasks == 0;
                    }
                    if (finished)
                        _finishedCv.notify_all();
                }
            });
        }
    }

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    // Destructor to stop the thread pool
    ~ThreadPool()
    {
        this->wait();
        {
            // Lock the queue to update the stop flag safely
            std::unique_lock<std::mutex> lock(_queueMutex);
            _stop = true;
        }

        // Notify all threads
        _cv.notify_all();

        // Joining all worker threads to ensure they have
        // completed their tasks
        for (auto& thread : _threads) {
            thread.join();
        }
    }

    int size() const noexcept
    {
        return _threads.size();
    }

    // Enqueue task for execution by the thread pool
    void enqueue(std::function<void()> task)
    {
        {
            std::unique_lock<std::mutex> lock(_queueMutex);
            if (_stop) {
                throw std::runtime_error("enqueue on stopped ThreadPool");
            }
            _pending_tasks++;
            _tasks.emplace(std::move(task));
        }
        _cv.notify_one();
    }

    void wait()
    {
        std::unique_lock<std::mutex> lock(_queueMutex);

        _finishedCv.wait(lock, [this] {
            return _pending_tasks == 0;
        });
    }

private:
    // Vector to store worker threads
    std::vector<std::thread> _threads;

    // Queue of tasks
    std::queue<std::function<void()> > _tasks;

    // Mutex to synchronize access to shared data
    std::mutex _queueMutex;

    // Condition variable to signal changes in the state of
    // the tasks queue
    std::condition_variable _cv;
    std::condition_variable _finishedCv;

    // Flag to indicate whether the thread pool should stop
    // or not
    bool _stop = false;
    size_t _pending_tasks = 0;
};


#endif /* THREADPOOL_HHP_ */
