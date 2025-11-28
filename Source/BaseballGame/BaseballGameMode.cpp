#include "BaseballGameMode.h"
#include "BaseballGameStateBase.h"
#include "BaseballPlayerController.h"
#include "BaseballPlayerState.h"
#include "CustomLibrary.h"
#include "EngineUtils.h"

void ABaseballGameMode::BeginPlay()
{
	Super::BeginPlay();

	AnswerString = GenerateAnswer();
	PlayerCount = 1;
}

void ABaseballGameMode::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	if (ABaseballPlayerController* BaseballPlayerController = Cast<ABaseballPlayerController>(NewPlayer); IsValid(BaseballPlayerController))
	{
		BaseballPlayerController->SystemMessageText = FText::FromString(TEXT("게임 서버에 연결했습니다."));
		
		if (ABaseballGameStateBase* BaseballGameState = GetGameState<ABaseballGameStateBase>(); IsValid(BaseballGameState))
		{
			//접속한 플레이이어의 이름을 "PlayerN"형식으로 정한다.
			FString NewName = TEXT("Player") + FString::FromInt(PlayerCount++);
			if (ABaseballPlayerState* BaseballPlayerState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(BaseballPlayerState))
			{
				BaseballPlayerState->PlayerNameString = NewName;
			}

			//접속한 플레이어 알림
			BaseballGameState->MulticastRPCBroadcastLoginOrLogoutMessage(NewName, true);
		}

		//접속한 플레이어 컨트롤러를 목록에 넣기
		AllPlayerControllers.Add(BaseballPlayerController);
	}
}

void ABaseballGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (ABaseballPlayerController* BaseballPlayerController = Cast<ABaseballPlayerController>(Exiting); IsValid(BaseballPlayerController))
	{
		//접속 종료한 플레이어 알림
		if (ABaseballGameStateBase* BaseballGameState = GetGameState<ABaseballGameStateBase>(); IsValid(BaseballGameState))
		{
			if (ABaseballPlayerState* BaseballPlayerState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(BaseballPlayerState))
			{
				BaseballGameState->MulticastRPCBroadcastLoginOrLogoutMessage(BaseballPlayerState->PlayerNameString, false);
			}
		}
		
		//접속을 종료한 플레이어 컨트롤러를 목록에서 제거
		AllPlayerControllers.Remove(BaseballPlayerController);

		//남은 플레이어가 답을 입력할 수 있는지 확인
		JudgeGame(nullptr, 0);
	}
	
}

FString ABaseballGameMode::GenerateAnswer()
{
	//중복 없는 3개의 숫자
	int32 Num1 = FMath::RandRange(1, 9);
	int32 Num2 = FMath::RandRange(1, 9);
	while (Num1 == Num2)
	{
		Num2 = FMath::RandRange(1, 9);
	}

	int32 Num3 = FMath::RandRange(1, 9);
	while (Num1 == Num3 || Num2 == Num3)
	{
		Num3 = FMath::RandRange(1, 9);
	}

	//3개의 숫자를 조합
	FString Answer = FString::Printf(TEXT("%d%d%d"), Num1, Num2, Num3);
	FCustomLibrary::PrintString(this, TEXT("Answer is Generated : ") + Answer);
	return Answer;
}

bool ABaseballGameMode::IsGuessNumberString(const FString& SubmittedString)
{
	//길이 안맞음
	if (SubmittedString.Len() != 3)
	{
		return false;
	}

	//0 또는 숫자가 아닌 문자 불허
	TSet<TCHAR> UniqueDigits;//중복 검사용 Set
	for (TCHAR C : SubmittedString)
	{
		if (!FChar::IsDigit(C) || C == '0')
		{
			return false;
		}
		
		UniqueDigits.Add(C);
	}

	//중복 문자 존재
	if (UniqueDigits.Num() != 3)
	{
		return false;
	}

	return true;
}

FJudgeInfo ABaseballGameMode::JudgeResult(const FString& SubmittedString)
{
	FJudgeInfo JudgeInfo = FJudgeInfo();

	for (int32 iNum = 0; iNum < 3; ++iNum)
	{
		//동일 위치에 동일 숫자가 있으면 스트라이크
		if (AnswerString[iNum] == SubmittedString[iNum])
		{
			JudgeInfo.StrikeCount++;
		}
		else//같은 숫자가 다른 위치에 있다면 볼
		{
			if (FString PlayerGuessChar = FString::Printf(TEXT("%c"), SubmittedString[iNum]); AnswerString.Contains(PlayerGuessChar))
			{
				JudgeInfo.BallCount++;				
			}
		}
	}
	
	//입력에 대한 결과
	return JudgeInfo;
}

void ABaseballGameMode::PrintChatMessageString(ABaseballPlayerController* BaseballPlayerController, const FString& ChatMessage)
{
	int Index = ChatMessage.Len() - 3;

	//채팅 내용 중 마지막 3개의 문자가 0이 아닌 숫자 3개라면 답 입력으로 취급하고 정답 체크
	//단, 이미 최대 시도 횟수를 채웠다면 더이상 답을 맞울 수 없다.
	const FString SubmittedString = ChatMessage.RightChop(Index);
	if (CanGuess(BaseballPlayerController) && IsGuessNumberString(SubmittedString))
	{
		//이 플레이어의 시도 횟수 증가
		IncreaseGuessCount(BaseballPlayerController);

		//정답 체크
		FJudgeInfo JudgeInfo = JudgeResult(SubmittedString);
		const FString JudgeResultString = JudgeInfo.ToString();

		//채팅과 결과를 각 플레이어에게 전달
		for (TActorIterator<ABaseballPlayerController> Iter(GetWorld()); Iter; ++Iter)
		{
			if (ABaseballPlayerController* PlayerController = *Iter; IsValid(PlayerController))
			{
				FString CombinedMessage = GuessCountInfo(BaseballPlayerController) + TEXT(" : ")  + ChatMessage + TEXT(" -> ") + JudgeResultString;
				PlayerController->ClientRPCPrintChatMessageString(CombinedMessage);
				JudgeGame(BaseballPlayerController, JudgeInfo.StrikeCount);
			}
		}
	}
	else//아니면 그냥 채팅으로 인식하고 전달
	{
		for (TActorIterator<ABaseballPlayerController> Iter(GetWorld()); Iter; ++Iter)
		{
			if (ABaseballPlayerController* PlayerController = *Iter; IsValid(PlayerController))
			{
				FString CombinedMessage = GuessCountInfo(BaseballPlayerController) + TEXT(" : ")  + ChatMessage;
				PlayerController->ClientRPCPrintChatMessageString(CombinedMessage);
			}
		}
	}
}

bool ABaseballGameMode::CanGuess(const ABaseballPlayerController* BaseballPlayerController)
{
	const ABaseballPlayerState* BaseballPlayerState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>();
	if (!IsValid(BaseballPlayerState))
		return false;

	return BaseballPlayerState->CurrentGuessCount < ABaseballPlayerState::MAX_GUESS_COUNT;
}

void ABaseballGameMode::IncreaseGuessCount(const ABaseballPlayerController* BaseballPlayerController)
{
	//시도 횟수 증가
	if (ABaseballPlayerState* BaseballPlayerState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(BaseballPlayerState))
	{
		BaseballPlayerState->CurrentGuessCount += 1;
	}
}

FString ABaseballGameMode::GuessCountInfo(const ABaseballPlayerController* BaseballPlayerController)
{
	ABaseballPlayerState* BaseballPlayerState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>();
	if (!IsValid(BaseballPlayerState))
		return TEXT("");

	return BaseballPlayerState->GuessCountInfo();
}

void ABaseballGameMode::JudgeGame(ABaseballPlayerController* BaseballPlayerController, int32 StrikeCount)
{
	//해당 플레이어가 정답을 맞춤
	if (StrikeCount == 3 && IsValid(BaseballPlayerController))
	{
		//모두에게 알림
		if (ABaseballPlayerState* WinnersState = BaseballPlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(WinnersState))
		{
			for (const auto& PlayerController : AllPlayerControllers)
			{
				if (ABaseballPlayerState* BaseballPlayerState = PlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(BaseballPlayerState))
				{
					FString ResultMessage = WinnersState->PlayerNameString + TEXT("님이 이겼습니다!");
					PlayerController->SystemMessageText = FText::FromString(ResultMessage);
				}
			}
		}

		//재시작
		GameRestart();
	}
	else
	{
		//모든 플레이어가 최대 시도 횟수를 채우면 무승부, 아니면 계속 진행
		bool bIsDraw = true;
		for (const auto& PlayerController : AllPlayerControllers)
		{
			if (ABaseballPlayerState* BaseballPlayerState = PlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(BaseballPlayerState))
			{
				if (BaseballPlayerState->CurrentGuessCount < ABaseballPlayerState::MAX_GUESS_COUNT)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		//무승부일경우
		if (bIsDraw)
		{
			for (const auto& PlayerController : AllPlayerControllers)
			{
				FString SystemMessage = TEXT("아무도 정답을 맞추지 못했습니다... (정답 : ") + AnswerString + TEXT(")");
				PlayerController->SystemMessageText = FText::FromString(SystemMessage);
			}

			//재시작
			GameRestart();
		}
	}
}

void ABaseballGameMode::GameRestart()
{
	//정답 다시 정하기
	AnswerString = GenerateAnswer();

	//모든 플레이어의 시도 횟수 초기화
	for (const auto& PlayerController : AllPlayerControllers)
	{
		if (ABaseballPlayerState* PlayerState = PlayerController->GetPlayerState<ABaseballPlayerState>(); IsValid(PlayerState))
		{
			PlayerState->CurrentGuessCount = 0;
		}
	}
}
