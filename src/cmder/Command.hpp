#pragma once
#include "PoseHandler.hpp"
#include <functional>
#include "CmderOrchestrator.hpp"
namespace adas{
    class MoveCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
           return orchestrator.Move(poseHandler);
        }
    };
    class TurnLeftCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler,const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnLeft(poseHandler);
            // ActionGroup actionGroup;
            // if(poseHandler.IsFast()){
            //     const auto action = poseHandler.IsReverse()?
            //     ActionType::BACKFORWARD_1_STEP_ACTION :
            //     ActionType::FORWARD_1_STEP_ACTION;
            //     actionGroup.PushAction(action);
            // }
            // const auto action = poseHandler.IsReverse()?
            // ActionType::REVERSE_TURNLEFT_ACTION :
            // ActionType::TURNLEFT_ACTION;
            // actionGroup.PushAction(action);
            // return actionGroup;
        }
    };
    class TurnRightCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnRight(poseHandler);
            // ActionGroup actionGroup;
            // if(poseHandler.IsFast()){
            //     const auto action = poseHandler.IsReverse()?
            //     ActionType::BACKFORWARD_1_STEP_ACTION :
            //     ActionType::FORWARD_1_STEP_ACTION;
            //     actionGroup.PushAction(action);
            // }
            // const auto action = poseHandler.IsReverse()?
            // ActionType::REVERSE_TURNRIGHT_ACTION :
            // ActionType::TURNRIGHT_ACTION;
            // actionGroup.PushAction(action);
            // return actionGroup;
        }
    };
    class FastCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            ActionGroup actionGroup;
            actionGroup.PushAction(ActionType::BE_FAST_ACTION);
            return actionGroup;
        }
    };
    class ReverseCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            ActionGroup actionGroup;
            actionGroup.PushAction(ActionType::BE_REVERSE_ACTION);
            return actionGroup;
        }
    };
    class TurnRoundCommand final {
    public:
        ActionGroup operator()(const PoseHandler& poseHandler, const CmderOrchestrator& orchestrator) const noexcept{
            return orchestrator.TurnRound(poseHandler);
            // if(poseHandler.IsReverse()){
            //     return ActionGroup();
            // }else {
            //     if(poseHandler.IsFast()){
            //         return ActionGroup({
            //             ActionType::FORWARD_1_STEP_ACTION,
            //             ActionType::TURNLEFT_ACTION,
            //             ActionType::FORWARD_1_STEP_ACTION,
            //             ActionType::TURNLEFT_ACTION,
            //         });
            //     }else {
            //         return ActionGroup({
            //             ActionType::TURNLEFT_ACTION,
            //             ActionType::FORWARD_1_STEP_ACTION,
            //             ActionType::TURNLEFT_ACTION,
            //         });
            //     }
            // }
        }
    };
}