#include "BaseballPlayerController.h"
#include "BaseballGameMode.h"
#include "BaseballPlayerState.h"
#include "UI/ChatInput.h"
#include "CustomLibrary.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

ABaseballPlayerController::ABaseballPlayerController()
{
	bReplicates = true;
	SystemMessageText = FText::GetEmpty();
}

void ABaseballPlayerController::BeginPlay()
{
	Super::BeginPlay();

	//이하의 내용은 로컬일때만 동작
	if (!IsLocalController())
		return;

	//UI 입력만 허용
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	//시스템 메세지 UI 생성
	if (IsValid(SystemMessageTextWidgetClass))
	{
		SystemMessageTextWidgetInstance = CreateWidget<UUserWidget>(this, SystemMessageTextWidgetClass);
		if (IsValid(SystemMessageTextWidgetInstance))
		{
			SystemMessageTextWidgetInstance->AddToViewport();
		}
	}

	//채팅 UI 생성
	if (IsValid(ChatInputWidgetClass))
	{
		ChatInputWidgetInstance = CreateWidget<UChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance))
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	} 
}

void ABaseballPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, SystemMessageText);
}

void ABaseballPlayerController::SetChatMessageString(const FString& ChatMessage)
{
	PreviousChatMessage = ChatMessage;
	if (IsLocalController())
	{
		//입력한 내용을 서버에 전달
		if (ABaseballPlayerState* BaseballPlayerState = Cast<ABaseballPlayerState>(PlayerState); IsValid(BaseballPlayerState))
		{
			ServerRPCPrintChatMessageString(ChatMessage);
		}
	}
}

void ABaseballPlayerController::PrintChatMessageString(const FString& ChatMessage, const FColor InColor)
{
	FCustomLibrary::PrintString(this, ChatMessage, 5.0f, InColor);
}

void ABaseballPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& ChatMessage)
{
	//클라이언트는 그저 자기 자신의 채팅 출력을 실행할 뿐
	PrintChatMessageString(ChatMessage, FColor::White);
}

void ABaseballPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& ChatMessage)
{
	//서버는 입력한 채팅이 답 입력 여부인지 확인한다.
	if (AGameModeBase* GameMode = UGameplayStatics::GetGameMode(this); IsValid(GameMode))
	{
		if (ABaseballGameMode* BaseballGameMode = Cast<ABaseballGameMode>(GameMode); IsValid(BaseballGameMode))
		{
			BaseballGameMode->PrintChatMessageString(this, ChatMessage);
		}
	}
}
