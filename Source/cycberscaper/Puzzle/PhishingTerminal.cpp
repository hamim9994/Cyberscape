#include "PhishingTerminal.h"
#include "PhishingPuzzleWidget.h"
#include "Components/BoxComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AISense_Hearing.h"
#include "UObject/ConstructorHelpers.h"

APhishingTerminal::APhishingTerminal()
{
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        Mesh->SetStaticMesh(CubeMesh.Object);
    }
    Mesh->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.6f));
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(Mesh);
    Trigger->SetBoxExtent(FVector(150.f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);

    auto Add = [this](const TCHAR* From, const TCHAR* Subject, const TCHAR* Body, bool bBad, const TCHAR* Why)
    {
        FPhishEmail Email;
        Email.From = From;
        Email.Subject = Subject;
        Email.Body = Body;
        Email.bIsPhishing = bBad;
        Email.Why = Why;
        Emails.Add(MoveTemp(Email));
    };
    // All names and domains are fictional (.example never resolves).
    Add(TEXT("it-support@vu-secure-login.example"), TEXT("URGENT: account closes in 1 hour"),
        TEXT("Send us your password now to keep your account."), true,
        TEXT("Urgency plus a request for your password. Real IT never asks for it."));
    Add(TEXT("library@university.example"), TEXT("Book due Friday"),
        TEXT("Your borrowed book is due Friday. Return it at the front desk."), false,
        TEXT("No link, no attachment, no secrets requested."));
    Add(TEXT("prize@free-laptop.example"), TEXT("You won a laptop!"),
        TEXT("Open claim_prize.exe to receive it."), true,
        TEXT("Unexpected prize with a program attached: a common malware trick."));
    Add(TEXT("cse-office@university.example"), TEXT("Seminar moved"),
        TEXT("Tomorrow's seminar moves to Room 204 at 11 AM."), false,
        TEXT("Ordinary notice that asks for nothing sensitive."));
    Add(TEXT("registrar@univers1ty.example"), TEXT("Verify your result"),
        TEXT("Log in through this link to see your grade."), true,
        TEXT("Look closely: the domain uses the digit 1 in place of the letter i."));
}

void APhishingTerminal::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &APhishingTerminal::OnEnter);
    Trigger->OnComponentEndOverlap.AddDynamic(this, &APhishingTerminal::OnLeave);
}

void APhishingTerminal::OnEnter(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    APawn* Pawn = Cast<APawn>(Other);
    APlayerController* PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
    if (!PC) return;
    EnableInput(PC);
    if (!bKeyBound && InputComponent)
    {
        InputComponent->BindKey(EKeys::E, IE_Pressed, this, &APhishingTerminal::OpenPuzzle);
        bKeyBound = true;
    }
}

void APhishingTerminal::OnLeave(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32)
{
    APawn* Pawn = Cast<APawn>(Other);
    if (APlayerController* PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr)
    {
        DisableInput(PC);
    }
}

void APhishingTerminal::OpenPuzzle()
{
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (bSolved || Widget || !PC || Emails.IsEmpty()) return;

    TArray<FPhishEmail> Round = Emails;
    for (int32 i = Round.Num() - 1; i > 0; --i) Round.Swap(i, FMath::RandRange(0, i));
    Round.SetNum(FMath::Clamp(EmailsPerRound, 1, Round.Num()));

    Widget = CreateWidget<UPhishingPuzzleWidget>(PC, UPhishingPuzzleWidget::StaticClass());
    Widget->Start(this, Round);
    Widget->AddToViewport(10);
    PC->SetInputMode(FInputModeUIOnly());
    PC->bShowMouseCursor = true;
}

void APhishingTerminal::ClosePuzzle()
{
    if (Widget) Widget->RemoveFromParent();
    Widget = nullptr;
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->SetInputMode(FInputModeGameOnly());
        PC->bShowMouseCursor = false;
    }
}

void APhishingTerminal::RaiseAlarm()
{
    if (AlarmSound) UGameplayStatics::PlaySoundAtLocation(this, AlarmSound, GetActorLocation());
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    UAISense_Hearing::ReportNoiseEvent(GetWorld(), GetActorLocation(), 1.f, Player, 0.f, TEXT("Alarm"));
    OnFailed.Broadcast();
}

void APhishingTerminal::Solve()
{
    bSolved = true;
    if (DoorToOpen)
    {
        DoorToOpen->SetActorHiddenInGame(true);
        DoorToOpen->SetActorEnableCollision(false);
    }
    OnSolved.Broadcast();
}
