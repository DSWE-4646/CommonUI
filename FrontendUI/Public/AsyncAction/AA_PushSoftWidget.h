// 版权声明：SiberianSledCat 保留所有权利
#pragma once

// 包含UE核心最小头文件（提供基础类型如FString、TArray等）
#include "CoreMinimal.h"
// 包含游戏标签容器头文件（支持FGameplayTag的定义和操作）
#include "GameplayTagContainer.h"
// 包含蓝图异步动作基类（当前类的父类，提供异步动作基础功能）
#include "Kismet/BlueprintAsyncActionBase.h"
// 包含自动生成的反射头文件（UE反射系统必需，存放类的元数据）
#include "AA_PushSoftWidget.generated.h"

// 前向声明：避免与UWD_ActivatableBase的头文件循环引用，仅声明该类存在
class UWD_ActivatableBase;

// 声明动态多播委托：用于在蓝图中广播UI组件推送的事件
// 模板参数OneParam表示委托带1个参数，类型为UWD_ActivatableBase*（推送的UI实例）
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushSoftWidgetDelegate, UWD_ActivatableBase*, PushedWidget);

/**
 * 蓝图异步动作类：封装UI组件的异步加载、推送流程，支持蓝图通过委托获取状态
 * 继承自UBlueprintAsyncActionBase，使其能在蓝图中作为异步节点使用
 */
UCLASS()
class FRONTENDUI_API UAA_PushSoftWidget : public UBlueprintAsyncActionBase
{
    GENERATED_BODY() // UE反射系统宏：自动生成类的反射信息（必须包含）

public:
    /**
     * 蓝图可调用的静态创建函数：初始化异步动作实例并返回
     * @param WorldContextObject 世界上下文对象（如Actor、Widget，用于获取当前UWorld）
     * @param OwningPlayerController 关联的玩家控制器（UI交互的玩家上下文）
     * @param InSoftWidgetClass 要加载的UI组件软引用（延迟加载，优化性能）
     * @param InWidgetStackTag 目标UI栈标签（定位要推送的UI容器）
     * @param bFocusOnNewlyPushedWidget 是否让新UI获得输入焦点（默认true）
     * @return 异步动作实例（蓝图通过该实例绑定委托）
     */
    UFUNCTION(BlueprintCallable, meta = (
        WorldContext = "WorldContextObject",  // 标记世界上下文参数（UE自动从中获取UWorld）
        HidePin = "WorldContextObject",       // 蓝图节点中隐藏该参数（自动推断上下文，简化节点）
        BlueprintInternalUseOnly = "true",    // 仅用于蓝图节点内部（用户无法直接调用，避免误用）
        DisplayName = "Push Soft Widget To Widget Stack"  // 蓝图中显示的友好名称
    ))
    static UAA_PushSoftWidget* PushSoftWidget(
        const UObject* WorldContextObject,
        APlayerController* OwningPlayerController,
        TSoftClassPtr<UWD_ActivatableBase> InSoftWidgetClass,
        UPARAM(meta = (Categories = "Frontend.WidgetStack")) FGameplayTag InWidgetStackTag,  // 标签分类（蓝图中显示为"Frontend.WidgetStack"分组）
        bool bFocusOnNewlyPushedWidget = true
    );

    /**
     * 重写父类的Activate函数：UE异步动作启动时自动调用，用于开始异步流程
     * 父类UBlueprintAsyncActionBase规定：所有异步动作需在此函数中启动核心逻辑
     */
    virtual void Activate() override;
    
    /**
     * 蓝图可绑定的委托：UI组件创建完成但尚未推送到栈中时广播
     * 蓝图中通过"Add On Widget Created Before Push"节点绑定回调（如初始化UI数据）
     */
    UPROPERTY(BlueprintAssignable)
    FOnPushSoftWidgetDelegate OnWidgetCreatedBeforePush;

    /**
     * 蓝图可绑定的委托：UI组件成功推送到栈中后广播
     * 蓝图中通过"Add After Push"节点绑定回调（如播放UI显示动画）
     */
    UPROPERTY(BlueprintAssignable)
    FOnPushSoftWidgetDelegate AfterPush;

private:
    // 缓存当前游戏世界的弱指针：避免异步操作中世界被销毁导致悬垂指针
    // TWeakObjectPtr自动处理无效引用（对象销毁后变为null）
    TWeakObjectPtr<UWorld> CachedOwningWorld;

    // 缓存拥有者玩家控制器的弱指针：关联UI的玩家上下文（如输入处理）
    TWeakObjectPtr<APlayerController> CachedOwningPC;

    // 缓存要加载的UI组件软引用：异步加载过程中需保持引用，避免资源被提前释放
    TSoftClassPtr<UWD_ActivatableBase> CachedSoftWidgetClass;

    // 缓存目标UI栈标签：异步流程中需使用该标签定位UI容器
    FGameplayTag CachedWidgetStackTag;

    // 缓存是否让新UI获得焦点的标志：异步流程中保持用户设置的参数
    bool bCachedFocusOnNewlyPushedWidget = false;
};