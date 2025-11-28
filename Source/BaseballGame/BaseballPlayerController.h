#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballPlayerController.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABaseballPlayerController();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	//채팅 입력
	void SetChatMessageString(const FString& ChatMessage);

	//채팅 출력
	void PrintChatMessageString(const FString& ChatMessage, const FColor InColor);

	//클라이언트에서 실행하는 채팅 출력 함수
	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& ChatMessage);

	//서버에서 실행하는 채팅 출력 및 정답 확인 함수
	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& ChatMessage);

	//시스템 메세지의 내용
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText SystemMessageText;
	
private:
	//시스템 메세지 UI 블루프린트
	UPROPERTY(EditDefaultsOnly, Category = "UI", meta = (AllowPrivateAccess = true))
	TSubclassOf<UUserWidget> SystemMessageTextWidgetClass;

	//화면에 생성된 시스템 메세지 UI
	UPROPERTY()
	TObjectPtr<UUserWidget> SystemMessageTextWidgetInstance;
	
	//채칭 UI 블루프린트
	UPROPERTY(EditDefaultsOnly, Category = "UI", meta = (AllowPrivateAccess = true))
	TSubclassOf<class UChatInput> ChatInputWidgetClass;

	//화면에 생성된 채팅 UI
	UPROPERTY()
	TObjectPtr<UChatInput> ChatInputWidgetInstance;

	//마지막으로 입력된 채팅 매세지
	FString PreviousChatMessage;
};
