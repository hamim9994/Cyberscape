#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CyberEscapeGameOverWidget.generated.h"

UCLASS()
class CYCBERSCAPER_API UCyberEscapeGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
};
