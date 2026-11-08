#include <utility>
#include <vector>

using namespace std;

class MyClass {
public:
  MyClass(vector<int> core_data) : m_core_data(std::move(core_data)) {};

  ~MyClass() = default;

  MyClass(const MyClass &other) = default;

  MyClass(MyClass &&other) noexcept
      : m_core_data(std::move(other.m_core_data)) {};

  MyClass &operator=(const MyClass &other) {
    MyClass temp{other};
    swap(temp);
    return *this;
  }

  MyClass &operator=(MyClass &&other) noexcept {
    MyClass temp{std::move(other)};
    swap(temp);
    return *this;
  }

  void swap(MyClass &other) noexcept {
    using std::swap;
    swap(m_core_data, other.m_core_data);
  }

private:
  vector<int> m_core_data;
};

MyClass createMyClassInstance() {
  MyClass temp{vector<int>{1, 2, 3}};
  return temp;
}
