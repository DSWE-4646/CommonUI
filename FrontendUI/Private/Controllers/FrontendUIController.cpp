// SiberianSledCat All Right Reserved


#include "Controllers/FrontendUIController.h"

#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"

void AFrontendUIController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);

	TArray<AActor*> FoundCameras;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("Default"), FoundCameras);

	if (!FoundCameras.IsEmpty())
	{
		SetViewTarget(FoundCameras[0]);
	}
}
