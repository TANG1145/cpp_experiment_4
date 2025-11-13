#include "ExecutorImpl.hpp"
#include "CmderFactory.hpp"
#include "Singleton.hpp"
#include <algorithm>
#include "BusOrchestrator.hpp"
#include "NormalOrchestrator.hpp"
#include "SportsCarOrchestrator.hpp"
//#include <unordered_map>
namespace adas{
    //根据车型参数创建不同的适配器
    Executor *Executor::NewExecutor(const Pose &pose,const ExecutorType executorType) noexcept{
        CmderOrchestrator* orchestrator = nullptr;
        switch (executorType){
            case ExecutorType::NORMAL: {
                orchestrator = new (std::nothrow) NormalOrchestrator();
                break;
            }

            case ExecutorType::SPORTS_CAR: {
                orchestrator = new(std::nothrow) SportsCarOrchestrator();
                break;
            }

            case ExecutorType::BUS: {
                orchestrator = new(std::nothrow) BusOrchestrator();
                break;
            }
        }
        return new(std::nothrow) ExecutorImpl(pose, orchestrator);
    }
    //初始化模拟类时赋值适配器对象
    ExecutorImpl::ExecutorImpl(const Pose &pose, CmderOrchestrator* orchestrator) noexcept : poseHandler(pose), orchestrator(orchestrator) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return poseHandler.Query();
    }
    
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);//使用指令工厂获取指令字符串对应的操作列表
        std::for_each(
            cmders.begin(),
            cmders.end(),
            [this](const Cmder &cmder) noexcept {
                cmder(poseHandler, *orchestrator).DoOperate(poseHandler);//调用Command移动类方法时传入适配器参数
            }
         );
    }
    
}