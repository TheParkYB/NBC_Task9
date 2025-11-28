#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseballPlayerState.generated.h"

UCLASS()
class BASEBALLGAME_API ABaseballPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	ABaseballPlayerState();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	//시도 횟수 현황
	FString GuessCountInfo();
	
	//플레이어 이름
	UPROPERTY(Replicated)
	FString PlayerNameString;

	//현재 시도 횟수
	UPROPERTY(Replicated)
	int32 CurrentGuessCount;

	//최대 시도 횟수
	static constexpr int32 MAX_GUESS_COUNT = 3;
};
