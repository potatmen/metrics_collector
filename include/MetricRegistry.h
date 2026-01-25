//
// Created by Anton Shatokhin on 30/12/2025.
//

#ifndef METRICREGISTRY_H
#define METRICREGISTRY_H

#include <string>
#include <mutex>
#include <unordered_map>
#include <fstream>
#include <thread>
#include <string_view>


#include "MetricTypeEnum.h"

class MetricRegistry {
public:
    static MetricRegistry &getInstance();

    void publish(MetricType metricType, std::string_view metricName, uint64_t value);

    MetricRegistry(const MetricRegistry &) = delete;

    MetricRegistry &operator=(const MetricRegistry &) = delete;

    ~MetricRegistry();

private:
    struct MetricBuffer {
        std::unordered_map<std::string, uint64_t> metrics[static_cast<size_t>(MetricType::Size)];
    };

    size_t selectedBuffer{0};
    MetricBuffer buffers[2];
    std::mutex producerMutex;
    std::ofstream producerFile;
    std::thread metricsCollectorThread;
    std::atomic<bool> running{true};

    explicit MetricRegistry(const std::string &file = "out.txt");

    MetricBuffer &swapBuffers();

    void store();
};

#endif //METRICREGISTRY_H
