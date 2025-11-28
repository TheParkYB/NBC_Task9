#include "BaseballGameStateBase.h"
#include "BaseballPlayerController.h"
#include "Kismet/GameplayStatics.h"

void ABaseballGameStateBase::MulticastRPCBroadcastLoginOrLogoutMessage_Implementation(const FString& NameString, const bool bIsLogin)
{
	if (HasAuthority())//서버가 아닐때만 동작
	{
		return;
	}
	
	//플레이어 접속 또는 접속 종료를 모두에게 알림
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0); IsValid(PlayerController))
	{
		if (ABaseballPlayerController* BaseballPlayerController = Cast<ABaseballPlayerController>(PlayerController); IsValid(BaseballPlayerController))
		{
			const FString NotificationString = NameString + (bIsLogin ? LOGIN_MESSAGE : LOGOUT_MESSAGE);
			BaseballPlayerController->PrintChatMessageString(NotificationString, FColor::Cyan);
		}
	}
	
}
