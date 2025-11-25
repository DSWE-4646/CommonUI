// SiberianSledCat All Right Reserved

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "FrontendUICommonButtonBase.generated.h"

class UCommonTextBlock;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta=(DisableNaiveTick))//将类设置为抽象不希望实例化而希望使用蓝图子类化在不调用tick函数产生堆栈开销的情况下避免每帧运行  
class FRONTENDUI_API UFrontendUICommonButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetTextOnButton(FText InText);

private:
	virtual void NativePreConstruct() override; //From UUSerWidget Interface,一旦修改内容就会调用该函数 

	virtual void NativeOnCurrentTextStyleChanged() override; //From UCommonButtonBase Interface,重载的这个函数会在按钮被悬停取消悬停选中以及取消选中时被调用

	virtual void NativeOnHovered() override;
	virtual void NativeOnUnhovered() override;
	
	UPROPERTY(meta = (BindWidgetOptional))
	UCommonTextBlock* CommonTextBlockOnButton;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FrontendUI Button", meta = (AllowPrivateAccess = "true"))
	FText DisplayTextOnButton;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FrontendUI Button", meta = (AllowPrivateAccess = "true"))
	bool bTextUpperCase = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FrontendUI Button", meta = (AllowPrivateAccess = "true"))
	FText DescriptionTextOnButton;
};
