#include "ExecutorImpl.hpp"

#include <new>

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept :pose(pose), isFast(false) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return pose;
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Move() noexcept{
        if(pose.heading == 'E') {++pose.x;}
        else if(pose.heading == 'W') {--pose.x;}
        else if(pose.heading == 'N') {++pose.y;}
        else if(pose.heading == 'S') {--pose.y;}
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        //遍历commands里面的每个指令cmd
        for(const auto cmd:commands)
        {
            //如果是M指令
            if(cmd=='M')
            {
                // if(!isFast){
                //     if(pose.heading == 'E') {++pose.x;}
                //     else if(pose.heading == 'W') {--pose.x;}
                //     else if(pose.heading == 'N') {++pose.y;}
                //     else if(pose.heading == 'S') {--pose.y;}
                // }
                // else{
                //     //处于加速状态
                // }
                Move();
            }
            else if(cmd == 'L') //如果是L指令
            {
                if(!isFast){
                    if(pose.heading=='E') {pose.heading='N';}
                    else if(pose.heading=='N') {pose.heading='W';}
                    else if(pose.heading=='W') {pose.heading='S';}
                    else if(pose.heading=='S') {pose.heading='E';}
                }             
                else{

                }   
                
            }
            else if(cmd=='R') //如果是R指令
            {
                if(!isFast){
                    if(pose.heading=='E') {pose.heading='S';}
                    else if(pose.heading=='S') {pose.heading='W';}
                    else if(pose.heading=='W') {pose.heading='N';}
                    else if(pose.heading=='N') {pose.heading='E';}
                }
                else{

                }
            }
            else if(cmd=='F'){
                isFast= !isFast;//每次收到F指令，切换isFast
            }        
        }
    }
    
}