// SiberianSledCat All Right Reserved

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"

#include "WD_ActivatableBase.generated.h"


class AFrontendUIController;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNaiveTick)) //将类设置为抽象 
class FRONTENDUI_API UWD_ActivatableBase : public UCommonActivatableWidget
{
	GENERATED_BODY()
protected:
	UFUNCTION(BlueprintPure)
	AFrontendUIController* GetOwningFrontendPlayerController();
	
	
private:
	TWeakObjectPtr<AFrontendUIController> CachedOwningController;
	
};
