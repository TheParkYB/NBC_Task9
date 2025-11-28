#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BaseballGameStateBase.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	//해당 이름의 플레이어가 접속하거나 접속 종료함을 알림
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginOrLogoutMessage(const FString& NameString, const bool bIsLogin);

private:
	const FString LOGIN_MESSAGE = TEXT("님이 입장하셨습니다.");
	const FString LOGOUT_MESSAGE = TEXT("님이 퇴장하셨습니다.");
};
