#pragma once
#include "SNFrameworkInternal.h"
#include "SNScene.h"
#include "SNGUIText.h"
#include "SNGUIPicture.h"
#include "SNSoftTimer.h"

// メニューOFF
// 0 - メニュー表示
// 1 - マップ作成メニュー表示
// 2 -
// 3 - 


class SNUserAppMenuOff : public SNScene
{
public:
	SNUserAppMenuOff();
	virtual ~SNUserAppMenuOff();

protected:
	virtual Void OnInitialize();

	virtual Void OnEntry();

	virtual Void OnExit();

	virtual Boolean OnPointingDevice();
	virtual Boolean OnGamePad();
	virtual Boolean OnInternalEvent();

	virtual Void OnCycle();

	virtual Void OnDraw();

private:
	SNGUIText TxtKeyMap;
	SNSoftTimer ButtonIconStsTimer;

	Boolean ButtonIconSts;
};

