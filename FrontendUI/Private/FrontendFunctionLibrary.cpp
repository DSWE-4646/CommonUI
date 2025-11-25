// SiberianSledCat All Right Reserved


#include "FrontendFunctionLibrary.h"
#include "FrontendDeveloperSettings/FrontendDeveloperSettings.h"

TSoftClassPtr<UWD_ActivatableBase> UFrontendFunctionLibrary::GetFrontendSoftWidgetClassByTag(UPARAM(meta = (Categories = "Frontend.Widget"))FGameplayTag InWidgetTag)
{
	const UFrontendDeveloperSettings* FrontendDeveloperSettings = GetDefault<UFrontendDeveloperSettings>();
	checkf(FrontendDeveloperSettings->FrontendWidgetMap.Contains(InWidgetTag),
		TEXT("无法找到该标签%s对应的控件!"),
		*InWidgetTag.ToString());//ToString返回的是一个Fstring类型的字符串数组对象 而C风格要求的是字符或字符串指针 因此加一个*获得字符串数组的指针 
	return FrontendDeveloperSettings->FrontendWidgetMap.FindRef(InWidgetTag);
}
