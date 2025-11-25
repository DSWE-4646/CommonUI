// SiberianSledCat All Right Reserved


#include "Wigets/WD_ActivatableBase.h"
#include "Controllers/FrontendUIController.h"

AFrontendUIController* UWD_ActivatableBase::GetOwningFrontendPlayerController()
{
	if (!CachedOwningController.IsValid())
	{
		CachedOwningController = GetOwningPlayer<AFrontendUIController>();
	}

	return CachedOwningController.IsValid()? CachedOwningController.Get() : nullptr; //缓存弱指针如果弱指针被销毁则重新获取
}
