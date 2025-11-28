#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseballGameMode.generated.h"

class ABaseballPlayerController;

//정답 판정용 구조체
struct FJudgeInfo
{
	int32 StrikeCount;
	int32 BallCount;

	FJudgeInfo()
	{
		StrikeCount = 0;
		BallCount = 0;
	}

	//판정 결과를 FString으로
	FString ToString()
	{
		//완전 오답
		if (StrikeCount == 0 && BallCount == 0)
			return TEXT("아웃!");
		
		return FString::Printf(TEXT("%d스트라이트 %d볼"), StrikeCount, BallCount);
	}
};

UCLASS()
class BASEBALLGAME_API ABaseballGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void OnPostLogin(AController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;;
	
	//정답 생성
	FString GenerateAnswer();

	//올바른 답 형식인지 검사
	bool IsGuessNumberString(const FString& SubmittedString);

	//제출한 답이 정답과 일치하는지 검사
	FJudgeInfo JudgeResult(const FString& SubmittedString);

	//채팅 출력
	void PrintChatMessageString(ABaseballPlayerController* BaseballPlayerController, const FString& ChatMessage);

	//지정한 플레이어가 시도 가능한지 확인
	bool CanGuess(const ABaseballPlayerController* BaseballPlayerController);

	//지정한 플레이어의 시도 횟수 증가
	void IncreaseGuessCount(const ABaseballPlayerController* BaseballPlayerController);

	//지정한 플레이어의 시도 횟수 정보
	FString GuessCountInfo(const ABaseballPlayerController* BaseballPlayerController);

	//지정한 플레이어에 대한 게임 결과 판정
	void JudgeGame(ABaseballPlayerController* BaseballPlayerController, int32 StrikeCount);
	
	//게임 재시작
	void GameRestart();

protected:
	//정답
	FString AnswerString;

	//모든 플레이어 컨트롤러
	TArray<TObjectPtr<ABaseballPlayerController>> AllPlayerControllers;

private:
	//접속한 플레이어 카운트
	int32 PlayerCount = 1;
};
