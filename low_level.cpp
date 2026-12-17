#include <Eigen/Dense>
#include <cpr/cpr.h>
#include <iostream>
#include <nlohmann/json.hpp>

int main() {
  nlohmann::json j = {{"status", "ok"}};
  Eigen::Matrix2d m = Eigen::Matrix2d::Identity();
  std::cout << "low_level pret: " << j.dump() << ", trace=" << m.trace()
            << std::endl;
  return 0;
}
