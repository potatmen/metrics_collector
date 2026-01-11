//
// Created by Anton Shatokhin on 4/1/2026.
//

#ifndef LOGPUBLISH_H
#define LOGPUBLISH_H

#include <string_view>
#include "MetricTypeEnum.h"
#include "MetricRegistry.h"

namespace metrics {
    inline void publish(const MetricType metricType, const std::string_view metricName, const uint64_t value) {
        MetricRegistry::getInstance().publish(metricType, metricName, value);
    }
}


#endif //LOGPUBLISH_H
