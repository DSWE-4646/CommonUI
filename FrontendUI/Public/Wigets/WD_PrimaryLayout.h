// SiberianSledCat All Right Reserved

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GameplayTagContainer.h" //FGameplayTag的包含 
#include "WD_PrimaryLayout.generated.h"

class UCommonActivatableWidgetContainerBase;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNaiveTick)) //将类设置为抽象 
class FRONTENDUI_API UWD_PrimaryLayout : public UCommonUserWidget
{
	GENERATED_BODY()
public: //3.通过Tag寻找控件 
	UCommonActivatableWidgetContainerBase* FindWidgetStackTag(const FGameplayTag& InTag) const;
protected:
	UFUNCTION(BlueprintCallable) //2.建立GameplayTag与控件栈的关联，后续可通过Tag查找栈 
	void RegisterWidgetStack(UPARAM(meta = (Categories = "Frontend.WidgetStack"))FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack);
private:
	UPROPERTY(Transient) //1.创建一个映射栈
	TMap<FGameplayTag,UCommonActivatableWidgetContainerBase*> RegisteredWidgetStackMap;
};
