#pragma once
#include "PoseHandler.hpp"
#include <functional>
namespace adas{
    
    //定义所有具体Command对象的抽象基类ICommand
    // class ICommand{
    // public:
    //     virtual ~ICommand()=default;
    //     virtual void DoOperate(PoseHandler& poseHandler) const noexcept =0;
    // };
    
    class MoveCommand final {
    public:
        // void DoOperate(PoseHandler& poseHandler) const noexcept override{
        //     if(poseHandler.IsFast()){
        //         poseHandler.Move();  
        //     }
        //     poseHandler.Move(); 
        // }
        // const std::function<void(PoseHandler& PoseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        //     if(poseHandler.IsFast()){
        //         poseHandler.Move();
        //     }
        //     poseHandler.Move();
        // };
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                poseHandler.Move();
            }
            poseHandler.Move();
        }
    };

    class TurnLeftCommand final {
    public:
        // const std::function<void(PoseHandler& PoseHandler)> operate = [](PoseHandler& poseHandler) noexcept{
        //     if(poseHandler.IsFast()){
        //         poseHandler.Move();
        //     }
        //     poseHandler.TurnLeft();
        // };
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                poseHandler.Move();
            }
            poseHandler.TurnLeft();
        }
    };

    class TurnRightCommand final {
    public:
        // const std::function<void(PoseHandler& PoseHandler)> operate = [](PoseHandler& poseHandler) noexcept{
        //     if(poseHandler.IsFast()){
        //         poseHandler.Move();
        //     }
        //     poseHandler.TurnRight();
        // };
        void operator()(PoseHandler& poseHandler) const noexcept {
            if(poseHandler.IsFast()){
                poseHandler.Move();
            }
            poseHandler.TurnRight();
        }
    };
    class FastCommand final {
    public:
        // const std::function<void(PoseHandler& PoseHandler)> operate = [](PoseHandler& poseHandler) noexcept{
        //     poseHandler.Fast();
        // };
        void operator()(PoseHandler& poseHandler) const noexcept {
            poseHandler.Fast();
        }
    };
}