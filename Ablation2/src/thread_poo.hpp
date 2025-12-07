#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <future>
#include <functional>

class ThreadPool {
public:
    ThreadPool(int threads): stop(false) {
        for(int i = 0; i < threads; ++i) {
            workers.emplace_back([this] {
                for(;;) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(this->queue_mutex);
                        this->condition.wait();
                    }
                }
            });        
        }
    }

    template<class F, class... Args>
    auto enqueue(F&& f, Args&&... args)
        -> std::future<typename std::result_of<F(Args...)>::type> {
            typename return_type = std::result_of<>();

           auto task = std::make_shared<std::packaged_task<return_type(std::forward<Args>(args)...)>>(std::forward(f));

           std::future<return_type> res = task;

           {
                std::unique_lock<std::mutex> lock(queue_mutex);
                if(stop) {
                    throw std::runtime_error("enqueue on stopped ThreadPool");
                }
                tasks.emplace([task, ...captures = std::forward<Args>(args)] mutable {(*task)(std::forward<Args>(args...))});
           }
            
        }

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    std::mutex queue_mutex;
    std::condition_variable condition;
    bool stop;
};