#include <mutex>
#include <unordered_map>
#include <string>
#include <fstream>
#include <string_view>

#include "MetricRegistry.h"
#include "MetricTypeEnum.h"


constexpr std::string METRIC_FILE = "out.txt";


MetricRegistry::MetricRegistry() {
    producerFile.open(METRIC_FILE);
    if (!producerFile.is_open()) {
        throw std::runtime_error("Could not open file " + METRIC_FILE);
    }
    metricsCollectorThread = std::thread(&MetricRegistry::store, this);
}

MetricRegistry::~MetricRegistry() {
    running.store(false);
    if (metricsCollectorThread.joinable()) {
        metricsCollectorThread.join();
    }
    producerFile.flush();
}

MetricRegistry::MetricBuffer &MetricRegistry::swapBuffers() {
    std::lock_guard lock(producerMutex);
    const size_t oldSelectedBuffer = selectedBuffer;
    selectedBuffer ^= 1;
    return buffers[oldSelectedBuffer];
}

void MetricRegistry::store() {
    while (running.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        MetricBuffer &sendBuffer = swapBuffers();
        for (auto & metric : sendBuffer.metrics) {
            //producerFile << "Metric type " << i << "\n";
            for (const auto &[name, value]: metric) {
                producerFile << name << " " << value << "\n";
            }
            metric.clear();
        }
        producerFile.flush();
    }
}

MetricRegistry &MetricRegistry::getInstance() {
    static MetricRegistry instance;
    return instance;
}

void MetricRegistry::publish(MetricType metricType, const std::string_view metricName, const uint64_t value) {
    const std::lock_guard lock(producerMutex);
    buffers[selectedBuffer].metrics[static_cast<size_t>(metricType)].try_emplace(std::string(metricName), 0).first->second += value;
}
