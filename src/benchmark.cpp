#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

// A implementacao commitada do VNS/MS-VNS esta em main.cpp. Renomeia-se a
// entrada original para reutilizar exatamente essas funcoes neste executavel.
#define main benchmark_original_main
#include "main.cpp"
#undef main

namespace {

using CategoryTimeLimits = std::array<std::vector<int>, 4>;

int parsePositiveInt(const std::string& value, const std::string& flag) {
  std::size_t pos = 0;
  const int parsed = std::stoi(value, &pos);
  if (pos != value.size() || parsed <= 0) {
    throw std::invalid_argument(flag + " deve ser um inteiro maior que zero");
  }
  return parsed;
}

int repetitionsFor(int timeLimit) {
  return timeLimit == 1000 ? 5 : 10;
}

std::vector<std::filesystem::path> listInstances(
    const std::filesystem::path& directory) {
  std::vector<std::filesystem::path> instances;
  for (const auto& entry : std::filesystem::directory_iterator(directory)) {
    if (entry.is_regular_file() && entry.path().extension() == ".txt") {
      instances.push_back(entry.path());
    }
  }
  std::sort(instances.begin(), instances.end());
  return instances;
}

void benchmarkInstance(const std::filesystem::path& instancePath,
                       const std::vector<int>& timeLimits) {
  std::string filepath = instancePath.string();
  Data data(filepath);
  const int D = data.getD();
  const int n = data.getSize();
  std::vector<int> d = data.getDi();
  std::vector<double> t = data.getTi();
  std::random_device rd;

  for (const int timeLimit : timeLimits) {
    const int repetitions = repetitionsFor(timeLimit);
    double best = std::numeric_limits<double>::infinity();
    double totalCost = 0.0;
    double totalTime = 0.0;

    for (int run = 0; run < repetitions; ++run) {
      std::mt19937 gen(rd());
      const auto start = std::chrono::steady_clock::now();
      Solution* solution =
          msVns(50 * n, 3 * D, timeLimit, d, t, n, D, gen);
      const double elapsed = std::chrono::duration<double>(
          std::chrono::steady_clock::now() - start).count();

      best = std::min(best, solution->cost);
      totalCost += solution->cost;
      totalTime += elapsed;
      delete solution;
    }

    const auto instanceName = instancePath.parent_path().filename() /
                              instancePath.filename();
    std::cout << std::left << std::setw(22) << instanceName.string()
              << std::right << std::setw(10) << timeLimit
              << std::setw(20) << std::fixed << std::setprecision(6) << best
              << std::setw(20) << totalCost / repetitions
              << std::setw(18) << std::setprecision(2)
              << totalTime / repetitions << '\n' << std::flush;
  }
}

}  // namespace

int main(int argc, char* argv[]) {
  std::filesystem::path root = "instances_rtvp";
  int maxInstances = 0;
  CategoryTimeLimits timeLimits;
  for (auto& limits : timeLimits) limits = {10, 50, 1000};
  std::array<bool, 4> hasCustomTimeLimits{};

  try {
    for (int i = 1; i < argc; ++i) {
      const std::string arg = argv[i];
      if (arg == "--help" || arg == "-h") {
        std::cout << "Uso: " << argv[0]
                  << " [DIR] [--instances N] [--catN-time SEGUNDOS]\n"
                  << "  --instances N   executa as N primeiras instancias de cada categoria\n"
                  << "  --cat1-time S   limite da categoria cat1 (repita para cat2..cat4 ou varios limites)\n"
                  << "Sem --catN-time, cada categoria usa 10, 50 e 1000 segundos.\n"
                  << "Repeticoes: 10 para 10/50s e 5 para 1000s; limites diferentes usam 10.\n";
        return 0;
      } else if (arg == "--instances") {
        if (++i >= argc) throw std::invalid_argument("falta N para --instances");
        maxInstances = parsePositiveInt(argv[i], "--instances");
      } else if (arg.rfind("--cat", 0) == 0 && arg.size() == 11 &&
                 arg.compare(6, 5, "-time") == 0 && arg[5] >= '1' &&
                 arg[5] <= '4') {
        if (++i >= argc) throw std::invalid_argument("falta o limite em segundos");
        const int limit = parsePositiveInt(argv[i], arg);
        const auto idx = static_cast<std::size_t>(arg[5] - '1');
        if (!hasCustomTimeLimits[idx]) {
          timeLimits[idx].clear();
          hasCustomTimeLimits[idx] = true;
        }
        timeLimits[idx].push_back(limit);
      } else if (!arg.empty() && arg[0] != '-') {
        if (root != "instances_rtvp") {
          throw std::invalid_argument("informe apenas um diretorio de instancias");
        }
        root = arg;
      } else {
        throw std::invalid_argument("opcao desconhecida: " + arg);
      }
    }
  } catch (const std::exception& error) {
    std::cerr << "Erro: " << error.what() << "\nUse --help para ver as opcoes.\n";
    return 1;
  }

  std::cout << std::left << std::setw(22) << "INSTANCIA" << std::right
            << std::setw(10) << "LIMITE(s)" << std::setw(20) << "MELHOR"
            << std::setw(20) << "MEDIA" << std::setw(18) << "TEMPO MED(s)"
            << '\n'
            << std::string(90, '-') << '\n' << std::flush;

  try {
    for (int category = 1; category <= 4; ++category) {
      const auto directory = root / ("cat" + std::to_string(category));
      if (!std::filesystem::is_directory(directory)) {
        throw std::runtime_error("Diretorio de instancias nao encontrado: " +
                                directory.string());
      }
      auto instances = listInstances(directory);
      if (maxInstances > 0 && instances.size() > static_cast<std::size_t>(maxInstances)) {
        instances.resize(static_cast<std::size_t>(maxInstances));
      }
      for (const auto& instance : instances) {
        benchmarkInstance(instance, timeLimits[static_cast<std::size_t>(category - 1)]);
      }
    }
  } catch (const std::exception& error) {
    std::cerr << "Erro: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
