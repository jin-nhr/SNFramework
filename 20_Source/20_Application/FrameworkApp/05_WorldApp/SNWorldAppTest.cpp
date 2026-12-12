#include "SNWorldAppTest.h"
#include "SNMusicPlayer.h"
#include "SNVirtualGamePad.h"
#include "SNWorld.h"
#include "SNGraphicsResManager.h"
#include "SNMath.h"
#include "SNInput.h"
#include "SNUserAppJumpPos.h"


SNWorldAppTest::SNWorldAppTest()
{
	WorldRunSts = false;

	return;
}

SNWorldAppTest::~SNWorldAppTest()
{
	return;
}

Void SNWorldAppTest::OnInitialize()
{
	SNWorldAppBase::OnInitialize();
	
	Win.SetSceneNum(3);
	Win.SetScene(&txtX);
	Win.SetScene(&txtY);
	Win.SetScene(&txtZ);

	Win.Initialize();

	return;
}

Void SNWorldAppTest::OnTerminate()
{
	SNWorldAppBase::OnTerminate();

	Win.Terminate();

	return;
}

Void SNWorldAppTest::OnEntry()
{
	SNMusicPlayer::Play(SNMusicLayerLowPri, SNMusicResEnterWorld);
	SNWorldAppBase::OnEntry();

	WorldView.SetFocusVisible(false);

	Win.Entry();

	Win.SetRect(784, 420, 160, 104);
	txtX.SetRect(16, 16, 128, 24);
	txtY.SetRect(16, 40, 128, 24);
	txtZ.SetRect(16, 64, 128, 24);

	txtX.SetText((String)L"X=%+06d");
	txtY.SetText((String)L"Y=%+06d");
	txtZ.SetText((String)L"Z=%+06d");

	SNWorld::GetPCObject()->RefInfo()->Code = SNWObjectchip::WObjectCodeBone;
	SNWorld::GetPCObject()->SetEnable(true);
	SNWorld::GetPCObject()->SetVisible(true);
	SNWorld::Pause();

	WorldRunSts = true;

	WorldView.SetVisibleMiniMap(true);

	SNWorld::SetGroundEffectUpdateMode(false);
	SNWorld::SetWorldTimeAcc(60);

	return;
}

Void SNWorldAppTest::OnExit()
{
	Win.Exit();

	SNWorldAppBase::OnExit();

	SNWorld::GetPCObject()->SetEnable(false);
	SNWorld::GetPCObject()->SetVisible(false);

	WorldRunSts = false;

	return;
}

Boolean SNWorldAppTest::OnGamePad()
{
	Boolean ret = true;
	SNWorldDir dir;
	Boolean dir_input = false;
	static Boolean bsts = false;

	// 操作説明
	if (SNVirtualGamePad::SelectPush())
	{
		// 操作説明表示要求
	}

	// 方向キー上
	if (SNVirtualGamePad::DPadUpPress())
	{
		SNWorld::GetPCObject()->Elevation(true);
	}

	// 方向キー下
	if (SNVirtualGamePad::DPadDownPress())
	{
		SNWorld::GetPCObject()->Elevation(false);
	}

	// 手前ブロック透過設定Down
	if (SNVirtualGamePad::L1Push() || SNVirtualGamePad::L1Repeat())
	{
		WorldView.ChangeTransparentFrontGround();
	}

	// 手前ブロック透過設定Up
	if (SNVirtualGamePad::R1Push() || SNVirtualGamePad::R1Repeat())
	{

	}

	// 拡大
	if (SNVirtualGamePad::RStkUpPush() || SNVirtualGamePad::RStkUpRepeat())
	{
		WorldView.UpViewScale();
	}

	// 縮小
	if (SNVirtualGamePad::RStkDownPush() || SNVirtualGamePad::RStkDownRepeat())
	{
		WorldView.DownViewScale();
	}

	// 左回転
	if (SNVirtualGamePad::RStkLeftPush() || SNVirtualGamePad::RStkLeftRepeat())
	{

	}

	// 右回転
	if (SNVirtualGamePad::RStkRightPush() || SNVirtualGamePad::RStkRightRepeat())
	{
		
	}


	// 左上
	if (SNVirtualGamePad::LStkLeftPress() && SNVirtualGamePad::LStkUpPress())
	{
		dir = WorldView.UpLeftToAngle();
		dir_input = true;
	}

	// 右上
	else if (SNVirtualGamePad::LStkRightPress() && SNVirtualGamePad::LStkUpPress())
	{
		dir = WorldView.UpRightToAngle();
		dir_input = true;
	}

	// 左下
	else if (SNVirtualGamePad::LStkLeftPress() && SNVirtualGamePad::LStkDownPress())
	{
		dir = WorldView.DownLeftToAngle();
		dir_input = true;
	}

	// 右下
	else if (SNVirtualGamePad::LStkRightPress() && SNVirtualGamePad::LStkDownPress())
	{
		dir = WorldView.DownRightToAngle();
		dir_input = true;
	}

	// 上
	else if (SNVirtualGamePad::LStkUpPress())
	{
		dir = WorldView.UpToAngle();
		dir_input = true;
	}

	// 下
	else if (SNVirtualGamePad::LStkDownPress())
	{
		dir = WorldView.DownToAngle();
		dir_input = true;
	}

	// 左
	else if (SNVirtualGamePad::LStkLeftPress())
	{
		dir = WorldView.LeftToAngle();
		dir_input = true;
	}

	// 右
	else if (SNVirtualGamePad::LStkRightPress())
	{
		dir = WorldView.RightToAngle();
		dir_input = true;

	}

	if (dir_input)
	{
		SNWorld::GetPCObject()->Walk(dir, SNWorld::DirToAngle(dir));
	}

	// 方向入力なし
	else
	{
		SNWorld::GetPCObject()->Stop();
	}

	// ジャンプ？
	if (SNVirtualGamePad::BPush())
	{
		bsts = true;
		JumpTimer.Start(100);
		SNWorld::GetPCObject()->Jump();
	}
	else if (SNVirtualGamePad::BRelease() && bsts)
	{
		bsts = false;
		SNWorld::GetPCObject()->JumpEnd();
	}
	else if (JumpTimer.IsTimeout() && bsts)
	{
		bsts = false;
		SNWorld::GetPCObject()->JumpEnd();
	}
	else if (SNVirtualGamePad::BPress() && bsts)
	{

	}
	else
	{
		bsts = false;
	}



	return ret;
}

Boolean SNWorldAppTest::OnInternalEvent()
{
	Boolean ret = false;

	if (SNEvent::InternalEvent[SNEventResultMenuMapCreate])
	{
		TransCode = SNTransitionCode0;
		ret = true;
	}

	// ワールドサスペンド
	else if (SNEvent::InternalEvent[SNEventResultWorldSuspend])
	{
		WorldRunSts = false;
		ret = true;
	}

	// ワールドリスタート
	else if (SNEvent::InternalEvent[SNEventResultWorldRestart])
	{
		if (SNWorld::IsSuspend())
		{
			WorldRunSts = true;
		}
		ret = true;
	}

	if (SNEvent::InternalEvent[SNEventResultMenuJumpPos])
	{
		SNWorld::GetPCObject()->SetPos(SNUserAppJumpPos::GetMoveToPos());
		WorldView.SetViewPos(SNUserAppJumpPos::GetMoveToPos());
		WorldView.SaveFocusRangeStart();
		SNWorld::SetCurrentPos(SNUserAppJumpPos::GetMoveToPos());
		SNWorld::Pause();
		ret = true;
	}

	return ret;
}

Void SNWorldAppTest::OnCycle()
{
	// ワールドのサスペンド制御
	if (SNWorld::IsSuspend())
	{
		if (SNWorld::IsReady())
		{
			// ワールド再開
			if (WorldRunSts)
			{
				SNWorld::Start();
			}
		}
	}
	else
	{
		// ワールド一時停止
		if (!WorldRunSts)
		{
			SNWorld::GetPCObject()->Stop();
			SNWorld::Pause();
		}
	}

	return;
}

Void SNWorldAppTest::OnPreDraw()
{
	SNWorldPos* pos = &SNWorld::GetPCObject()->RefInfo()->Pos;

	// PC座標をViewにセットする
	WorldView.SetViewPos(pos);
	SNWorld::SetCurrentPos(pos);

	txtX.SetValue((Int64)SNMath::FloorToInt(pos->X));
	txtY.SetValue((Int64)SNMath::FloorToInt(pos->Y));
	txtZ.SetValue((Int64)SNMath::FloorToInt(pos->Z));

	SNWorldAppBase::OnPreDraw();
	Win.PreDraw();

	return;
}

Void SNWorldAppTest::OnDraw()
{
	SNWorldAppBase::OnDraw();

	Win.Draw();

	return;
}

