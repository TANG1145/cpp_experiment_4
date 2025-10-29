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
    private:
        //私有数据成员，汽车当前姿态
        Pose pose;
        //是否处于加速状态，默认是false
        bool isFast;
        void Move(void) noexcept;
        void TurnLeft(void) noexcept;
        void TurnRight(void) noexcept;
        void Fast(void) noexcept;//切换加速状态
        bool IsFast(void) const noexcept;//查询当前是否处于加速状态
        
        class ICommand{
        public:
            virtual ~ICommand()=default;
            virtual void DoOperate(ExecutorImpl& ExecutorImpl) const noexcept =0;
        };
        
        class MoveCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override{
                executor.Move();
            }
        };

        class TurnLeftCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override{
                executor.TurnLeft();
            }
        };

        class TurnRightCommand final : public ICommand{
        public:
            void DoOperate(ExecutorImpl& executor) const noexcept override{
                executor.TurnRight();
            }
        };
    // private:
    //     Pose pose;
    //     bool fast{false};//记录是否处于加速状态
    //     class FastCommand{
    //     public:
    //         virtual ~FastCommand()=default;
    //         virtual void DoOperate(ExecutorImpl& ExecutorImpl) const noexcept=0;
    //     };
    //     class Fast final : public FastCommand{
    //     public:
    //         void DoOperate(ExecutorImpl& executor) const noexcept override{
    //             executor.Fast();
    //         }
    //     };
    //     class IsFast final : public FastCommand{
    //     public:
    //         void DoOperate(ExecutorImpl& executor) const noexcept override{
    //             executor.IsFast();
    //         }
    //     };

   };
}