#pragma once
#include "PoseHandler.hpp"
#include <functional>
namespace adas{
    class MoveCommand final {
    public:
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                if(poseHandler.IsReverse())
                    poseHandler.Backward();
                else poseHandler.Forward();
            }
            if(poseHandler.IsReverse())
                poseHandler.Backward();
            else poseHandler.Forward();
        }
    };
    class TurnLeftCommand final {
    public:
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                if(poseHandler.IsReverse()){
                    poseHandler.Backward();
                    poseHandler.TurnRight();
                }
                else{
                    poseHandler.Forward();
                    poseHandler.TurnLeft();
                }
            }
            else if(poseHandler.IsReverse()) poseHandler.TurnRight();
            else poseHandler.TurnLeft();
        }
    };
    class TurnRightCommand final {
    public:
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                if(poseHandler.IsReverse()){
                    poseHandler.Backward();
                    poseHandler.TurnLeft();
                }
                else{
                    poseHandler.Forward();
                    poseHandler.TurnRight();
                }
            }
            else if(poseHandler.IsReverse()) poseHandler.TurnLeft();
            else poseHandler.TurnRight();
            
        }
    };
    class FastCommand final {
    public:
        void operator()(PoseHandler& poseHandler) const noexcept {
            poseHandler.Fast();
        }
    };
    class ReverseCommand final {
    public:
        void operator()(PoseHandler& poseHandler) const noexcept {
            poseHandler.Reverse();
        }
    };
}