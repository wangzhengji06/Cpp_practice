// Problem: BAsed on the order of one string, check other string, if there is
// same character, put it at front, all the way until the order string is done,
// then place the rest elements at the tail

// Initial Thought:
// A direct iteration sounds weird. For example I have  c b a, but my s is a b c
// d. The problem here is I already sanned a and b when I am trying for c, but
// that information is not used. Worst case it is O(n^2).
//

// Gap: This question asks for some kind of sorting, so you automatically think
// about sorting algorithm. In fact the fastest way is to rebuild.

// Final Thought: iterate agaginst s, create a map with char and int count.
// Iterate against order, for each matching char, modify s. For the rest, add to
// tail.

#include <array>
#include <string>

using namespace std;

class Solution {
public:
  string customSortString(string order, string s) {
    array<int, 26> count{};

    for (char c : s) {
      ++count[c - 'a'];
    }

    size_t index = 0;

    for (char c : order) {
      int &n = count[c - 'a'];
      while (n > 0) {
        s[index++] = c;
        --n;
      }
    }

    for (int i = 0; i < 26; ++i) {
      while (count[i] > 0) {
        s[index++] = static_cast<char>('a' + i);
        --count[i];
      }
    }

    return s;
  }
};
