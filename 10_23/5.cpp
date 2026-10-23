#include <condition_variable>
#include <mutex>
#include <print>
#include <queue>
#include <thread>

using namespace std;

static queue<int> q;
mutex my_mutex;
condition_variable cv;

void Consume() {
  for (int i = 0; i < 10; ++i) {
    unique_lock lock{my_mutex};
    cv.wait(lock, [] { return !q.empty(); });
    int x = q.front();
    q.pop();
    lock.unlock();
    println("{}", x);
  }
}

void Produce() {
  for (int i = 0; i < 10; ++i) {
    {
      lock_guard lock{my_mutex};
      q.push(i);
    }
    cv.notify_one();
  }
}

int main() {
  thread job1{Consume};
  thread job2{Produce};
  job1.join();
  job2.join();
}
