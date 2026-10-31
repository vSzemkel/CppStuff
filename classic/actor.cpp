
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <format>
#include <functional>
#include <iostream>
#include <latch>
#include <print>
#include <mutex>
#include <stop_token>
#include <thread>
#include <vector>

// Actor Model
// Actor keeps working thread and queue of requests to process
// Any thread can schedule work to be processed asynchronously on actor thread

template <typename T>
class actor_t
{
  public:
    /*
     * Starts worker thread to process double buffering queue with constructor callable argument
     */
    actor_t(std::function<void(int, T)> process_work)
        : _process_work(std::move(process_work))
        , _worker(std::bind_front(&actor_t::run_loop, this))
    {
    }

    /*
     * Pushes a job request to the active work queue
     */
    void push(const T& work)
    {
        std::unique_lock lock{_mutex};
        _receiving_queue.push_back(work);
        lock.unlock();
        _condv.notify_one();
    }

    /*
    * Terminates worker thread possibly having unfinished jobs
    */
    void join()
    {
        _worker.request_stop();
        _worker.join();
    }

    /*
     * Terminates worker thread and completes unfinished work on callers thread
     */
    void join_drain()
    {
        join();
        std::unique_lock lock{_mutex};
        std::swap(_receiving_queue, _processed_queue);
        lock.unlock();
        work();
    }

    /*
     * Returns processed jobs counter
     */
    size_t get_processed_count() const { return _counter; }

  private:
    void run_loop(std::stop_token st)
    {
        while (!st.stop_requested()) {
            std::unique_lock lock{_mutex};
            _condv.wait(lock, st, [this] { return !_receiving_queue.empty(); });

            std::swap(_receiving_queue, _processed_queue);
            lock.unlock();

            work();
            _processed_queue.clear();
        }

        std::println(std::cerr, "Actor {:0>5} terminates after completing {} jobs.", std::this_thread::get_id(), size_t(_counter));
    }

    void work()
    {
        std::println(std::cerr, "Actor {:0>5} next jobs chunk of size {}.", std::this_thread::get_id(), _processed_queue.size());

        int ord = 0;
        for (const auto& w : _processed_queue)
            _process_work(++ord, w);

        _counter += _processed_queue.size();
    }

    std::vector<T> _receiving_queue, _processed_queue;
    std::function<void(int, T)> _process_work;
    std::condition_variable_any _condv;
    std::atomic<size_t> _counter{};
    std::jthread _worker;
    std::mutex _mutex;
};

/***************************** TESTING ************************** */

using hr_clock_t = std::chrono::high_resolution_clock;
using duration_t = std::chrono::duration<double, std::milli>;

std::atomic<size_t> total_jobs_count{};
std::vector<std::jthread> type1_workers(350);
std::vector<std::jthread> type2_workers(150);
std::latch job_scheduling_latch{static_cast<ptrdiff_t>(type1_workers.size() + type2_workers.size())};

struct work_t
{
    std::thread::id thread_id{std::this_thread::get_id()};
    hr_clock_t::time_point created{hr_clock_t::now()};
    int message_id;
};

void work(const int ord, const work_t& w)
{
    // std::this_thread::sleep_for(std::chrono::milliseconds{1});
    const duration_t duration = hr_clock_t::now() - w.created;
    std::print(std::cout, "Executor {:0>5}, chunk_ord {:0>3}, job {:0>2} from thread {:0>5} processed in {}.", std::this_thread::get_id(), ord, w.message_id, w.thread_id, duration);
    std::cout << std::endl; // intentional
}

actor_t<work_t> superstar{work};

void type1_worker()
{
    const int local_jobs_count = 7;
    total_jobs_count += local_jobs_count;

    for (int i = 0; i < local_jobs_count; ++i) {
        std::this_thread::sleep_for(duration_t{200});
        work_t w;
        w.message_id = i;
        superstar.push(w);
    }

    job_scheduling_latch.count_down();
}

void type2_worker()
{
    const int local_jobs_count = 16;
    total_jobs_count += local_jobs_count;

    for (int i = 0; i < local_jobs_count; ++i) {
        std::this_thread::sleep_for(duration_t{150});
        work_t w;
        w.message_id = 100 + i;
        superstar.push(w);
    }

    job_scheduling_latch.count_down();
}

int main(int, char**)
{
    for (auto& t : type1_workers)
        t = std::jthread{type1_worker};
    for (auto& t : type2_workers)
        t = std::jthread{type2_worker};

    // do something useful instead
    std::this_thread::sleep_for(duration_t{500});

    job_scheduling_latch.wait();
    superstar.join_drain();
    std::println(std::cerr, "Main thread {:0>5} finished. Progress ({}/{})", std::this_thread::get_id(), superstar.get_processed_count(), size_t(total_jobs_count));
}

/*

Format:
clang-format -i actor.cpp

Compile:
clang++.exe -Wall -Wextra -g -O0 -std=c++23 actor.cpp -o actor.exe
g++ -Wall -Wextra -g3 -Og -std=c++23 -fsanitize=address actor.cpp -o actor

*/
