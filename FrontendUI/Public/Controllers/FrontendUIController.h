// SiberianSledCat All Right Reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FrontendUIController.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API AFrontendUIController : public APlayerController
{
	GENERATED_BODY()

	protected:
	 virtual void OnPossess(APawn* aPawn) override;	//From APlayerController Interface
	
};
