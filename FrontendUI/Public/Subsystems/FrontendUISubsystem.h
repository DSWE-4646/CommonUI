#pragma once
#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h" // 引入游戏实例子系统基类
#include "FrontendUISubsystem.generated.h"    // 必需：生成反射代码

class UWD_PrimaryLayout; // 前置声明主布局控件类
class UWD_ActivatableBase;
class FrontendUICommonButtonBase;

enum class EAsyncPushWidgetState : uint8
{
	OnCreatedBeforePush,
	AfterPush
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FShowDescriptionOfButtonDelegate, UFrontendUICommonButtonBase*, BroadcastingButton, FText, DescriptionText);

/**
 * 前端UI子系统：管理全局UI布局，生命周期与GameInstance绑定
 */
UCLASS()
class FRONTENDUI_API UFrontendUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	// 静态访问函数：通过世界上下文对象获取子系统实例 [1,4](@ref)
	static UFrontendUISubsystem* Get(const UObject* WorldContextObject);

	// 重写：决定子系统是否应被创建（引擎自动调用） [4](@ref)
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	// 注册主布局控件到子系统（蓝图可调用） [3](@ref)
	UFUNCTION(BlueprintCallable)
	void RegisterCreatedPrimaryLayout(UWD_PrimaryLayout* InCreatedWidget);

	// 函数声明：异步加载并推送软引用的UI组件到指定UI栈
	// 参数说明：
	// - InWidgetStackTag：目标UI栈的标签（用于定位要放入的UI容器）
	// - InSoftWidgetClass：要加载的UI组件的软类引用（延迟加载，优化性能）
	// - AsyncPushStateCallback：异步推送过程中的状态回调（通知外部加载和推送的各阶段）
	void PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag,
			TSoftClassPtr<UWD_ActivatableBase> InSoftWidgetClass,
			TFunction<void(EAsyncPushWidgetState, UWD_ActivatableBase*)> AsyncPushStateCallback);

	UPROPERTY(BlueprintAssignable)
	FShowDescriptionOfButtonDelegate ShowDescriptionOfButton;
	
private:
	// 存储主布局控件指针（Transient：仅运行时有效，不序列化到磁盘） [3](@ref)
	UPROPERTY(Transient)
	UWD_PrimaryLayout* CreatedPrimaryLayout;
};