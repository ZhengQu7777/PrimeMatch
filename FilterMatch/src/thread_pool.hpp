#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>

class ThreadPool {
public:
    ThreadPool(int threads) : stop(false) {
        for(int i = 0; i < threads; ++i) {
            workers.emplace_back([this] {
                for(;;) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(this->queue_mutex);
                        this->condition.wait(lock, [this]{ return this->stop || !this->tasks.empty(); }); 
                        // 如果 wait() 的判断方法没有加 this->stop 的话，那么当任务队列为空，且该线程池对象调用析构函数被销毁时，主线程会在join()处阻塞，发生死锁；
                        if(this->stop && this->tasks.empty()) {
                           return; 
                        }
                        task = std::move(this->tasks.front());
                        this->tasks.pop();
                    }
                    task();
                }
            });

        }   
    }

    template<class F, class... Args> // class... 模板参数包
    auto enqueue(F&& f, Args&&... args) // Args... 函数参数包
        -> std::future<typename std::result_of<F(Args...)>::type> {
            using return_type = typename std::result_of<F(Args...)>::type;

            auto task = std::make_shared<std::packaged_task<return_type()>>(
                std::bind(std::forward<F>(f), std::forward<Args>(args)...)
                // 虽然 args 传入为引用，
            );

            std::future<return_type> res = task->get_future();

            {
                std::unique_lock<std::mutex> lock(queue_mutex);
                if(stop) {
                    throw std::runtime_error("enqueue on stopped ThreadPool");
                }
                tasks.emplace([task]{(*task)();}); 
                // 不能直接 task.emplace(*task)， 相当于调用 function<void()>(*task), 
                // 传入参数 *task 相当于左值， std::function 将调用拷贝构造函数， 但 packaged_task is move-only. 
            }
            condition.notify_one();
            return res;
        }
    
    // enqueue 另一种解耦性更好的实现方式，但需要 C++20 支持
    // auto task = std::make_shared<packaged_task<return_type(Args...)>>(std::forward<F>(f));
    // task.emplace([task, ...args = std::forward<Args>(args)]() mutable {
    //     (*task)(std::move(args)...) 
    //     });

    ~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            stop = true;
        }

        condition.notify_all();
        for(std::thread &worker : workers) {
            worker.join();
        }
    }
    


private: 
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    std::mutex queue_mutex;
    std::condition_variable condition;
    bool stop;
};