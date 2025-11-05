#pragma once

#include "Executor.hpp"
#include <string>

namespace adas{
    /*
        Executor的具体实现
    */
   class ExecutorImpl final: public Executor{
    public:
        //构造函数
        explicit ExecutorImpl(const Pose& pose) noexcept;
        //默认析构函数
        ~ExecutorImpl() noexcept = default;

        //不能拷贝
        ExecutorImpl(const ExecutorImpl &) = delete;
        //不能赋值
        ExecutorImpl &operator=(const ExecutorImpl&) = delete;
    
    public:
        //查询当前汽车姿态，是父类抽象方法Query的具体实现
        Pose Query(void) const noexcept override;
        //第二阶段新增加的纯虚函数，执行一个用字符串表示的指令
        void Execute(const std::string &commands) noexcept override;
    public:
        //私有数据成员，汽车当前姿态
        Pose pose;
        bool fast{false};//记录是否处于加速状态
        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept;//切换加速状态
        bool IsFast(void) const noexcept;//查询当前是否处于加速状态
        
        // //定义所有具体Command对象的抽象基类ICommand
        // class ICommand{
        // public:
        //     virtual ~ICommand()=default;
        //     virtual void DoOperate(ExecutorImpl& ExecutorImpl) const noexcept =0;
        // };
        
        // class MoveCommand final : public ICommand{
        // public:
        //     void DoOperate(ExecutorImpl& executor) const noexcept override{
        //         if(executor.IsFast()){
        //           executor.Move();  
        //         }
        //         executor.Move(); 
        //     }
        // };

        // class TurnLeftCommand final : public ICommand{
        // public:
        //     void DoOperate(ExecutorImpl& executor) const noexcept override{
        //         if(executor.IsFast()){
        //             executor.Move();
        //         }
        //         executor.TurnLeft();
        //     }
        // };

        // class TurnRightCommand final : public ICommand{
        // public:
        //     void DoOperate(ExecutorImpl& executor) const noexcept override{
        //         if(executor.IsFast()){
        //             executor.Move();
        //         }
        //         executor.TurnRight();
        //     }
        // };
        // class FastCommand final : public ICommand{
        // public:
        //     void DoOperate(ExecutorImpl& executor) const noexcept override{
        //         executor.Fast();
        //     }
        // };

   };
}