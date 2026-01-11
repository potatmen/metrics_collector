//
// Created by Anton Shatokhin on 4/1/2026.
//

#include <thread>
#include <chrono>
#include <fstream>
#include <gtest/gtest.h>

#include "logPublish.h"


struct MetricsTestParams {
    int threadNum;
    int iterNum;
};

class MetricsParamTest : public ::testing::TestWithParam<MetricsTestParams> {

protected:
    void SetUp() override {
        std::remove("out.txt");
    }

    void TearDown() override {
        std::remove("out.txt");
    }

};

INSTANTIATE_TEST_SUITE_P(
    MetricsStress,
    MetricsParamTest,
    ::testing::Values(
        MetricsTestParams{1, 412},
        MetricsTestParams{2, 10},
        MetricsTestParams{2, 3141},
        MetricsTestParams{4, 874},
        MetricsTestParams{4, 3},
        MetricsTestParams{8, 212}
    )
);

TEST_P(MetricsParamTest, ThreadingTest) {
    const auto [producersCount, iterNum] = GetParam();
    std::vector<std::thread> producers;
    producers.reserve(producersCount);
    for (int i = 0; i < producersCount; ++i) {
        producers.emplace_back([iterNum] {
            for (int i = 0; i < iterNum; i++) {
                metrics::publish(MetricType::Counter, "one", 1);
                metrics::publish(MetricType::Counter, "two", 1);
                metrics::publish(MetricType::Counter, "three", 1);
            }
        });
    }
    for (auto &t: producers) {
        t.join();
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(400));

    std::ifstream fin("out.txt");

    std::string metricName;
    std::unordered_map<std::string, int> metrics;

    while (fin >> metricName) {
        int cnt;
        fin >> cnt;
        metrics[metricName] += cnt;
    }

    ASSERT_FALSE(metrics.empty());

    for (const auto& [_, count] : metrics) {
        ASSERT_EQ(count, producersCount * iterNum);
    }
}
