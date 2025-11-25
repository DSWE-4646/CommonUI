#include "Subsystems/FrontendUISubsystem.h"
#include "FrontenDebugHelper.h" // 调试工具
#include "Engine/AssetManager.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Wigets/WD_ActivatableBase.h"
#include "Wigets/WD_PrimaryLayout.h"


// 获取子系统实例的静态函数
UFrontendUISubsystem* UFrontendUISubsystem::Get(const UObject* WorldContextObject) {
	if (GEngine) {
		// 通过世界上下文对象安全获取UWorld [4](@ref)
		UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
		if (World && World->GetGameInstance()) {
			// 从GameInstance中获取本子系统实例 [1](@ref)
			return World->GetGameInstance()->GetSubsystem<UFrontendUISubsystem>();
		}
	}
	return nullptr; // 引擎未初始化或世界无效
}

// 子系统创建条件检查
bool UFrontendUISubsystem::ShouldCreateSubsystem(UObject* Outer) const {
	// 1. 转换Outer为UGameInstance（CastChecked：失败则触发断言崩溃） [4](@ref)
	UGameInstance* GameInstance = CastChecked<UGameInstance>(Outer);
    
	// 2. 专用服务器无需UI子系统 → 跳过创建 [4](@ref)
	if (!GameInstance->IsDedicatedServerInstance()) {
		// 3. 检查是否存在子类：避免父类与子类同时实例化 [1](@ref)
		TArray<UClass*> FoundClasses;
		GetDerivedClasses(GetClass(), FoundClasses); // 获取所有派生类
		return FoundClasses.IsEmpty(); // 无子类时才创建父类
	}
	// 4. 专用服务器回退父类逻辑（默认返回true） [4](@ref)
	return Super::ShouldCreateSubsystem(Outer);
}

// 注册主布局控件
void UFrontendUISubsystem::RegisterCreatedPrimaryLayout(UWD_PrimaryLayout* InCreatedWidget) {
	check(InCreatedWidget); // 非空断言：防止无效指针
	CreatedPrimaryLayout = InCreatedWidget; // 存储控件指针
	Debug::Print(TEXT("Primary layout widget stored")); // 调试输出
}

// 函数实现：UFrontendUISubsystem类的成员函数，负责具体的异步加载和推送逻辑
void UFrontendUISubsystem::PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag,
	TSoftClassPtr<UWD_ActivatableBase> InSoftWidgetClass,
	TFunction<void(EAsyncPushWidgetState, UWD_ActivatableBase*)> AsyncPushStateCallback
	)
{
	// 开发环境断言：确保传入的软引用UI类不为空（防止无效参数导致后续逻辑出错）
	// 注意：check仅在开发/调试模式生效，发布版本会被移除
	check(!InSoftWidgetClass.IsNull());

	// 发起异步资源加载：通过UE的资源管理器和流式加载管理器实现非阻塞加载
	// 1. UAssetManager::Get()：获取全局唯一的资源管理器单例
	// 2. GetStreamableManager()：获取流式加载管理器（负责异步加载资源）
	// 3. RequestAsyncLoad()：发起异步加载请求，接收两个参数：
	//    - 第一个参数：要加载的资源路径（从软类引用转换而来）
	//    - 第二个参数：加载完成后的回调委托（资源加载完后自动执行）
	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),  // 转换软类引用为资源路径
		
		// 创建加载完成的回调委托（使用Lambda表达式定义回调逻辑）
		FStreamableDelegate::CreateLambda(
			// Lambda捕获列表：显式声明需要访问的外部变量
			// - InSoftWidgetClass：要加载的UI软类引用（用于获取加载后的类）
			// - this：当前类实例指针（用于访问类成员，如CreatedPrimaryLayout）
			// - InWidgetStackTag：目标UI栈标签（用于定位UI容器）
			// - AsyncPushStateCallback：外部传入的状态回调（用于通知进度）
			[InSoftWidgetClass, this, InWidgetStackTag, AsyncPushStateCallback]()
			{
				// 1. 获取加载完成的UI类（从软引用中提取已加载的UClass）
				// UClass是UE中类的元数据类型，代表这个UI组件的类定义
				UClass* LoadedWidgetClass = InSoftWidgetClass.Get();
				
				// 开发环境断言：确保UI类加载成功且主布局对象已创建
				// CreatedPrimaryLayout是当前类的成员变量，代表主UI布局根节点
				check(LoadedWidgetClass && CreatedPrimaryLayout)

				// 2. 根据标签查找目标UI栈（容器）
				// UCommonActivatableWidgetContainerBase：可激活UI组件的容器基类（UI栈）
				// FindWidgetStackTag：通过标签从主布局中查找对应的UI容器
				UCommonActivatableWidgetContainerBase* FoundWidgetStack = 
					CreatedPrimaryLayout->FindWidgetStackTag(InWidgetStackTag);

				// 3. 向找到的UI栈中添加UI组件实例
				// AddWidget<UWD_ActivatableBase>：模板方法，创建并添加指定类型的UI组件
				// 返回值：创建成功的UI组件实例指针
				UWD_ActivatableBase* CreatedWidget = FoundWidgetStack->AddWidget<UWD_ActivatableBase>(
					LoadedWidgetClass,  // 传入已加载的UI类，用于创建实例
					
					// 子回调：UI实例创建完成但尚未推送到栈中时触发
					[AsyncPushStateCallback](UWD_ActivatableBase& CreatedWidgetInstance)
					{
						// 调用外部回调，通知状态：UI已创建但未推送
						// 传递状态枚举和UI实例指针给外部
						AsyncPushStateCallback(EAsyncPushWidgetState::OnCreatedBeforePush, &CreatedWidgetInstance);
					}
				);

				// 4. UI组件成功推送到栈中后，再次调用外部回调
				// 通知状态：推送完成，并传递最终的UI实例指针
				AsyncPushStateCallback(EAsyncPushWidgetState::AfterPush, CreatedWidget);
			}
		)
	);
}
