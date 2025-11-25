// SiberianSledCat All Right Reserved


#include "Wigets/Components/FrontendUICommonButtonBase.h"

#include "CommonTextBlock.h"
#include "Subsystems/FrontendUISubsystem.h"

void UFrontendUICommonButtonBase::SetTextOnButton(FText InText)
{
	if (CommonTextBlockOnButton && !InText.IsEmpty())
		CommonTextBlockOnButton->SetText(bTextUpperCase? InText.ToUpper() : InText);
}

void UFrontendUICommonButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();

	SetTextOnButton(DisplayTextOnButton);
}

void UFrontendUICommonButtonBase::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();

	if (CommonTextBlockOnButton && GetCurrentTextStyleClass())
		CommonTextBlockOnButton->SetStyle(GetCurrentTextStyleClass());
}

void UFrontendUICommonButtonBase::NativeOnHovered() //Handle the broadcast 
{
	Super::NativeOnHovered();

	if (!DescriptionTextOnButton.IsEmpty())
		UFrontendUISubsystem::Get(this)->ShowDescriptionOfButton.Broadcast(this,DescriptionTextOnButton);
}

void UFrontendUICommonButtonBase::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();

	UFrontendUISubsystem::Get(this)->ShowDescriptionOfButton.Broadcast(this,FText::GetEmpty());
}
