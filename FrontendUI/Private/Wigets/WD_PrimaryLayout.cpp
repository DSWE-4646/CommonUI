// SiberianSledCat All Right Reserved


#include "Wigets/WD_PrimaryLayout.h"
#include "FrontenDebugHelper.h"

UCommonActivatableWidgetContainerBase* UWD_PrimaryLayout::FindWidgetStackTag(const FGameplayTag& InTag) const
{
	checkf(RegisteredWidgetStackMap.Contains(InTag), TEXT("在主布局中无法找到这个%s标签对应的控件"), *InTag.ToString());

	return RegisteredWidgetStackMap.FindRef(InTag);
}

void UWD_PrimaryLayout::RegisterWidgetStack(UPARAM(meta = (Categories = "Frontend.WidgetStack"))FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack)
{
	if (!IsDesignTime()) //It's design time返回值为false的时候代表 处于游戏runtime而不是在编辑器中
	{
		if (!RegisteredWidgetStackMap.Contains(InStackTag))//当这个映射不包含这个标签时将标签与堆栈一起添加进去
		{
			RegisteredWidgetStackMap.Add(InStackTag, InStack); //防止在编辑器中注册堆栈或多次注册相同的堆栈

			//Debug::Print(TEXT("Widget Stack Registered under the tag") + InStackTag.ToString());
		}
	}
}