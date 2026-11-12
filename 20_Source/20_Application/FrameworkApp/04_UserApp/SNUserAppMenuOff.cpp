#include "SNUserAppMenuOff.h"
#include "SNVirtualGamePad.h"
#include "SNVirtualPointingDevice.h"
#include "SNFocus.h"
#include "SNGraphicsResManager.h"
#include "SNGraphicsDevice.h"
#include "SNGUIDef.h"
#include "SNFixedString.h"

SNUserAppMenuOff::SNUserAppMenuOff()
{
	return;
}

SNUserAppMenuOff::~SNUserAppMenuOff()
{
	return;
}

Void SNUserAppMenuOff::OnInitialize()
{
	TxtKeyMap.Initialize();

	ButtonIconStsTimer.Initialize();

	TxtKeyMap.SetRect(32, 520, 0, 0);
	TxtKeyMap.ScaleH = 0.5;
	TxtKeyMap.ScaleV = 0.5;
	TxtKeyMap.SetText(SNFixedString::KeyMapGuide);

	return;
}

Void SNUserAppMenuOff::OnEntry()
{
	ButtonIconStsTimer.Start(SNSystemConfig::GUIButtonIconAnimeInterval);

	return;
}

Void SNUserAppMenuOff::OnExit()
{
	ButtonIconStsTimer.Stop();

	return;
}


Boolean SNUserAppMenuOff::OnPointingDevice()
{
	Boolean ret = false;

	if (SNVirtualPointingDevice::MidButton())
	{
		SNFocus::CallbackPushButton();

		TransCode = SNTransitionCode0;

		ret = true;
	}

	return ret;
}

Boolean SNUserAppMenuOff::OnGamePad()
{
	Boolean ret = false;
	Boolean menu = SNVirtualGamePad::StartPush();
	Boolean keymap = SNVirtualGamePad::SelectPush();

	if (menu)
	{
		SNFocus::CallbackPushButton();

		TransCode = SNTransitionCode0;

		ret = true;
	}

	else if (keymap)
	{
		SNFocus::CallbackPushButton();
		
		SNEvent::EventResult[SNEventResultDspKeyMap] = true;

		ret = true;
	}

	return ret;
}

Boolean SNUserAppMenuOff::OnInternalEvent()
{
	Boolean ret = false;

	if (SNEvent::InternalEvent[SNEventResultDspCreationMenu])
	{
		SNFocus::CallbackPushButton();

		TransCode = SNTransitionCode1;

		ret = true;
	}

	return ret;
}

Void SNUserAppMenuOff::OnCycle()
{
	if (ButtonIconStsTimer.IsTimeout())
	{
		ButtonIconSts = ~ButtonIconSts;
		ButtonIconStsTimer.Restart();
	}

	return;
}

Void SNUserAppMenuOff::OnDraw()
{
	SNGUIDef::ButtonIconID id;
	SNRect src_rect;
	SNRect dst_rect;

	SNBitmap* bmp = SNGraphicsResManager::GetResource(SNGraphicsResGUIAndWorld);

	if (ButtonIconSts)
	{
		id = SNGUIDef::ButtonIconSelOff;
	}
	else
	{
		id = SNGUIDef::ButtonIconSelOn;
	}

	src_rect.PointX = SNGUIDef::ButtonIconPos[id].X;
	src_rect.PointY = SNGUIDef::ButtonIconPos[id].Y;
	src_rect.Width = SNGUIDef::ButtonIconSize.Width;
	src_rect.Height = SNGUIDef::ButtonIconSize.Height;

	dst_rect.PointX = 8;
	dst_rect.PointY = 520;
	dst_rect.Width = src_rect.Width;
	dst_rect.Height = src_rect.Height;

	SNGraphicsDevice::DrawImage(&dst_rect, bmp, &src_rect);


	TxtKeyMap.Draw();


	return;
}
