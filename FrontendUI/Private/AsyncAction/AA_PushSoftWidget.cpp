// 版权声明：SiberianSledCat 保留所有权利
#include "AsyncAction/AA_PushSoftWidget.h"  // 包含当前类的头文件
#include "Subsystems/FrontendUISubsystem.h"  // 包含前端UI子系统头文件（用于调用推送逻辑）
#include "Wigets/WD_ActivatableBase.h"      // 包含UI组件基类头文件（可能是笔误：应为Widgets）

/**
 * 静态创建函数实现：初始化异步动作实例并缓存参数
 */
UAA_PushSoftWidget* UAA_PushSoftWidget::PushSoftWidget(
    const UObject* WorldContextObject,
    APlayerController* OwningPlayerController,
    TSoftClassPtr<UWD_ActivatableBase> InSoftWidgetClass,
    UPARAM(meta = (Categories="Frontend.WidgetStack"))FGameplayTag InWidgetStackTag,
    bool bFocusOnNewlyPushedWidget
)
{
    // 开发环境断言：确保传入的UI软引用不为空（防止无效参数导致后续逻辑出错）
    checkf(!InSoftWidgetClass.IsNull(), TEXT("PushSoftWidgetToStack was passed a null soft widget class"));

    // 检查全局引擎实例是否有效（GEngine是UE全局引擎指针，为null时引擎未初始化）
    if (GEngine)
    {
        // 从世界上下文对象中获取当前游戏世界（UWorld）
        // EGetWorldErrorMode::ReturnNull表示获取失败时返回null（而非触发断言）
        if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull))
        {
            // 创建当前异步动作实例（使用UE的NewObject，确保纳入垃圾回收和反射系统）
            UAA_PushSoftWidget* Node = NewObject<UAA_PushSoftWidget>();
            
            // 缓存参数到私有成员（异步流程中需使用，避免原参数被提前释放）
            Node->CachedOwningWorld = World;                   // 缓存游戏世界
            Node->CachedOwningPC = OwningPlayerController;     // 缓存玩家控制器
            Node->CachedSoftWidgetClass = InSoftWidgetClass;   // 缓存UI软引用
            Node->CachedWidgetStackTag = InWidgetStackTag;     // 缓存UI栈标签
            // 注意：此处可能是笔误，应为成员变量赋值（原代码写成了局部变量）
            Node->bCachedFocusOnNewlyPushedWidget = bFocusOnNewlyPushedWidget;  

            // 将实例注册到游戏实例（GameInstance）：确保异步过程中实例不被提前销毁
            // 游戏实例生命周期与游戏一致，注册后实例会被游戏实例持有引用
            Node->RegisterWithGameInstance(World);

            // 返回实例给蓝图（蓝图通过该实例绑定OnWidgetCreatedBeforePush和AfterPush委托）
            return Node;
        }
    }

    // 若获取世界失败（如引擎未初始化），返回null
    return nullptr;
}

/**
 * 重写Activate函数：启动异步加载和推送UI的核心逻辑
 * 当蓝图调用PushSoftWidget并获取实例后，UE会自动调用此函数
 */
void UAA_PushSoftWidget::Activate()
{
    Super::Activate();  // 调用父类Activate（确保基类初始化逻辑执行）

    // 获取前端UI子系统实例（通过缓存的游戏世界作为上下文）
    // UFrontendUISubsystem::Get是子系统的静态访问函数（之前分析过的逻辑）
    UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CachedOwningWorld.Get());

    // 调用子系统的异步推送函数，传入缓存的参数和状态回调
    FrontendUISubsystem->PushSoftWidgetToStackAsync(
        CachedWidgetStackTag,          // 目标UI栈标签
        CachedSoftWidgetClass,         // 要加载的UI软引用
        // Lambda回调：处理UI推送过程中的不同状态（EAsyncPushWidgetState）
        [this](EAsyncPushWidgetState InPushState, UWD_ActivatableBase* PushedWidget)
        {
            // 根据状态枚举处理不同阶段的逻辑
            switch (InPushState)
            {
                // 状态1：UI已创建但尚未推送到栈中
                case EAsyncPushWidgetState::OnCreatedBeforePush:
                    // 设置UI组件的拥有者玩家控制器（关联输入和交互上下文）
                    PushedWidget->SetOwningPlayer(CachedOwningPC.Get());
                    // 广播OnWidgetCreatedBeforePush委托（通知蓝图：UI已创建可初始化）
                    OnWidgetCreatedBeforePush.Broadcast(PushedWidget);
                    break;  // 注意：原代码缺少break，可能导致逻辑穿透（建议补充）

                // 状态2：UI已成功推送到栈中
                case EAsyncPushWidgetState::AfterPush:
                    // 广播AfterPush委托（通知蓝图：UI已显示可执行后续操作）
                    AfterPush.Broadcast(PushedWidget);

                    // 若需要让新UI获得焦点（用户参数为true）
                    if (bCachedFocusOnNewlyPushedWidget)
                    {
                        // 获取UI中期望获得焦点的子组件（由UWD_ActivatableBase实现）
                        if (UWidget* WidgetToFocus = PushedWidget->GetDesiredFocusTarget())
                        {
                            WidgetToFocus->SetFocus();  // 设置输入焦点到该组件
                        }
                    }

                    // 标记异步动作已完成：通知UE可以销毁当前实例（释放资源）
                    SetReadyToDestroy();
                    break;

                default:
                    break;
            }
        }
    );
}