#pragma once
#include "SNFrameworkInternal.h"
#include "SNScene.h"

// 操作説明
// 0
// 1
// 2
// 3 - アプリ終了

class SNSysAppKeyMapping : public SNScene
{
public:


public:
	// コンストラクタ
	SNSysAppKeyMapping();

	// デストラクタ
	virtual ~SNSysAppKeyMapping();

protected:
	virtual Void OnEntry();

	virtual Boolean OnNotifyEvent();

	virtual Boolean OnInternalEvent();

private:

};

