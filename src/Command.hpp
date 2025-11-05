#pragma once
#include "PoseHandler.hpp"

namespace adas{
    
    //定义所有具体Command对象的抽象基类ICommand
    class ICommand{
    public:
        virtual ~ICommand()=default;
        virtual void DoOperate(PoseHandler& poseHandler) const noexcept =0;
    };
    
    class MoveCommand final : public ICommand{
    public:
        void DoOperate(PoseHandler& poseHandler) const noexcept override{
            if(poseHandler.IsFast()){
                poseHandler.Move();  
            }
            poseHandler.Move(); 
        }
    };

    class TurnLeftCommand final : public ICommand{
    public:
        void DoOperate(PoseHandler& poseHandler) const noexcept override{
            if(poseHandler.IsFast()){
                poseHandler.Move();
            }
            poseHandler.TurnLeft();
        }
    };

    class TurnRightCommand final : public ICommand{
    public:
        void DoOperate(PoseHandler& poseHandler) const noexcept override{
            if(poseHandler.IsFast()){
                poseHandler.Move();
            }
            poseHandler.TurnRight();
        }
    };
    class FastCommand final : public ICommand{
    public:
        void DoOperate(PoseHandler& poseHandler) const noexcept override{
            poseHandler.Fast();
        }
    };
}