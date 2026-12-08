#include <cstdint>
#include <filesystem>
#include <print>
#include <string>
#include <tuple>
#include <utility>

namespace fs = std::filesystem;

// 1. 输出当前工作目录
void printCurrentDirectory() {
  std::println("{}", fs::current_path().string());
}

// 2. 判断文件还是目录
void fileOrDirectory(const fs::path &p) {
  std::println("is file: {}", fs::is_regular_file(p));
  std::println("is directory: {}", fs::is_directory(p));
}

// 3. 获取文件大小和最后修改时间
std::pair<std::uintmax_t, fs::file_time_type>
getSizeWriteTime(const fs::path &p) {
  return {fs::file_size(p), fs::last_write_time(p)};
}

// 4. 拼接路径
fs::path joinPath(const fs::path &p1, const fs::path &p2) { return p1 / p2; }

// 4. 分解路径
std::tuple<fs::path, fs::path, fs::path> getInfo(const fs::path &p) {
  return {p.parent_path(), p.filename(), p.extension()};
}

// 辅助函数：输出目录项信息
void printEntry(const fs::directory_entry &entry) {
  if (entry.is_regular_file()) {
    std::println("File: {}", entry.path().string());
  } else if (entry.is_directory()) {
    std::println("Directory: {}", entry.path().string());
  } else {
    std::println("Other: {}", entry.path().string());
  }
}

// 5. 普通目录遍历
void printFileSubFolder(const fs::path &p) {
  for (const auto &entry : fs::directory_iterator(p)) {
    printEntry(entry);
  }
}

// 6. 创建指定目录及其父目录
bool createDirectory(const fs::path &p) { return fs::create_directories(p); }

// 7. 删除指定文件或空目录
bool removePath(const fs::path &p) { return fs::remove(p); }

// 7. 递归删除目录及其内容
std::uintmax_t removePathRecursive(const fs::path &p) {
  return fs::remove_all(p);
}

// 8. 复制指定文件到目标目录
bool copyFile(const fs::path &source, const fs::path &destination) {
  return fs::copy_file(source, destination / source.filename());
}

// 9. 移动指定文件到目标目录
void moveFile(const fs::path &source, const fs::path &destination) {
  fs::rename(source, destination / source.filename());
}

// 10. 递归遍历目录
void printFileSubFolderRecursive(const fs::path &p) {
  for (const auto &entry : fs::recursive_directory_iterator(p)) {
    printEntry(entry);
  }
}

int main() {
  printCurrentDirectory();

  // Examples:
  // fileOrDirectory("2.cpp");
  // auto [size, time] = getSizeWriteTime("2.cpp");
  // auto path = joinPath("/home/wang", "project");
  // auto [parent, filename, ext] = getInfo("src/main.cpp");

  // printFileSubFolder(fs::current_path());
  // printFileSubFolderRecursive(fs::current_path());

  // createDirectory("backup/subdir");
  // copyFile("2.cpp", "backup");
  // moveFile("2.cpp", "backup");
  // removePath("backup/2.cpp");
  // removePathRecursive("backup");

  return 0;
}
