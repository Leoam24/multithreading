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
  const std::string url = "http://localhost:8000";

  while (true) {
    cpr::Response r = cpr::Get(cpr::Url{url});
    if (r.status_code != 200) {
      std::cerr << "Erreur GET (" << r.status_code << "): " << r.error.message
                << std::endl;
      break;
    }

    Task task(json::parse(r.text));
    std::cout << "Minion C++: Execution de la tache " << task.identifier
              << " (size=" << task.size << ")" << std::endl;
    task.work();

    cpr::Response post_r =
        cpr::Post(cpr::Url{url}, cpr::Body{task.to_json().dump()},
                  cpr::Header{{"Content-Type", "application/json"}});
    if (post_r.status_code != 200) {
      std::cerr << "Erreur POST (" << post_r.status_code
                << "): " << post_r.error.message << std::endl;
      break;
    }
    std::cout << "Minion C++: Tache " << task.identifier << " terminee en "
              << task.time << "s" << std::endl;
  }

  return 0;
}
