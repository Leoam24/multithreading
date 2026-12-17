#include <Eigen/Dense>
#include <chrono>
#include <cpr/cpr.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

class Task {
public:
  int identifier;
  int size;
  Eigen::MatrixXd a;
  Eigen::VectorXd b;
  Eigen::VectorXd x;
  double time;

  explicit Task(int size, int identifier = 0)
      : identifier(identifier), size(size),
        a(Eigen::MatrixXd::Random(size, size)),
        b(Eigen::VectorXd::Random(size)), x(Eigen::VectorXd::Zero(size)),
        time(0.0) {}

  explicit Task(const json &j)
      : identifier(j.at("identifier").get<int>()),
        size(j.at("size").get<int>()), a(size, size), b(size), x(size),
        time(j.at("time").get<double>()) {
    const auto &ja = j.at("a");
    const auto &jb = j.at("b");
    const auto &jx = j.at("x");
    for (int i = 0; i < size; ++i) {
      b(i) = jb[i].get<double>();
      x(i) = jx[i].get<double>();
      for (int k = 0; k < size; ++k) {
        a(i, k) = ja[i][k].get<double>();
      }
    }
  }

  void work() {
    auto start = std::chrono::steady_clock::now();
    x = a.partialPivLu().solve(b);
    auto end = std::chrono::steady_clock::now();
    time = std::chrono::duration<double>(end - start).count();
  }

  json to_json() const {
    std::vector<std::vector<double>> va(size, std::vector<double>(size));
    std::vector<double> vb(size);
    std::vector<double> vx(size);
    for (int i = 0; i < size; ++i) {
      vb[i] = b(i);
      vx[i] = x(i);
      for (int k = 0; k < size; ++k) {
        va[i][k] = a(i, k);
      }
    }
    return json{
        {"identifier", identifier},
        {"size", size},
        {"a", va},
        {"b", vb},
        {"x", vx},
        {"time", time},
    };
  }
};

int main() {
  Task t(50, 1);
  t.work();
  double err = (t.a * t.x - t.b).norm();

  std::string dumped = t.to_json().dump();
  Task t2(json::parse(dumped));
  double diff = (t2.x - t.x).norm();

  std::cout << "Task " << t2.identifier << " (size=" << t2.size << ") "
            << "resolue en " << t2.time << "s | erreur Ax-b=" << err
            << " | diff JSON=" << diff << std::endl;
  return 0;
}
