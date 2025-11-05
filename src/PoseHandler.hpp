#pragma once

#include "Executor.hpp"

namespace adas {
    class PoseHandler final {
        public:
            PoseHandler(const Pose& pose) noexcept;
            PoseHandler(const PoseHandler&) = delete; //禁止拷贝构造
            PoseHandler& operator=(const PoseHandler&) = delete; //禁止拷贝赋值
        public:

            void Move(void) noexcept;
            void TurnLeft(void) noexcept;
            void TurnRight(void) noexcept;
            void Fast(void) noexcept;//切换加速状态
            bool IsFast(void) const noexcept;//查询当前是否处于加速状态
            //查询当前汽车姿态，是父类抽象方法Query的具体实现
            Pose Query(void) const noexcept ;
        
        private:
            Pose pose;       //当前位置  
            bool fast{false};//记录是否处于加速状态    
    };
}