#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <stdexcept>

class ThreadPool {
public:
    // Constructor: Launches a fixed number of worker threads
    ThreadPool(size_t threads) : stop(false) {
        for(size_t i = 0; i < threads; ++i)
            workers.emplace_back(
                [this] {
                    while(true) {
                        std::function<void()> task;

                        {
                            // LOCK: Acquire mutex to access the task queue safely
                            std::unique_lock<std::mutex> lock(this->queue_mutex);
                            
                            // WAIT: Sleep until a task is available or the pool is stopped
                            this->condition.wait(lock,
                                [this]{ return this->stop || !this->tasks.empty(); });
                            
                            // Exit if stopped and queue is empty
                            if(this->stop && this->tasks.empty())
                                return;
                            
                            // Retrieve task
                            task = std::move(this->tasks.front());
                            this->tasks.pop();
                        } // UNLOCK: Mutex is released here automatically (RAII)

                        // Execute task outside the lock
                        task();
                    }
                }
            );
    }

    // Add new work item to the pool
    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args) 
        -> std::future<typename std::result_of<F(Args...)>::type> {
        
        using return_type = typename std::result_of<F(Args...)>::type;

        // Package the task so it can be stored in the queue
        auto task = std::make_shared<std::packaged_task<return_type()>>(
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );
        
        std::future<return_type> res = task->get_future();
        {
            std::unique_lock<std::mutex> lock(queue_mutex);

            // Don't allow enqueueing after stopping the pool
            if(stop)
                throw std::runtime_error("enqueue on stopped ThreadPool");

            tasks.emplace([task](){ (*task)(); });
        }
        
        // Notify one waiting thread that work is available
        condition.notify_one();
        return res;
    }

    // Destructor: Join all threads
    ~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            stop = true;
        }
        condition.notify_all(); // Wake up all threads to let them finish
        for(std::thread &worker: workers)
            worker.join();
    }

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    
    std::mutex queue_mutex;
    std::condition_variable condition;
    bool stop;
};

#endif
