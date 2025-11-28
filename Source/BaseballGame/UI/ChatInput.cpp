#include "ChatInput.h"
#include "Components/EditableTextBox.h"
#include "BaseballGame/BaseballPlayerController.h"

void UChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		ChatInputBox->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);		
	}	
}

void UChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		ChatInputBox->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	//엔터 입력에만 반응함
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* PlayerController = GetOwningPlayer();
		if (IsValid(PlayerController) == true)
		{
			ABaseballPlayerController* BaseballPlayerController = Cast<ABaseballPlayerController>(PlayerController);
			if (IsValid(BaseballPlayerController) == true)
			{
				//내용 전송하기
				BaseballPlayerController->SetChatMessageString(Text.ToString());

				ChatInputBox->SetText(FText());
			}
		}
	}
}
