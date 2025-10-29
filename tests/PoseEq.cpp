#include <gtest/gtest.h>
#include <memory>

#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas{
    //ÖØÔØPoseµÄ==
    bool operator==(const Pose &lhs, const Pose &rhs)
    {
        return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
    }
}