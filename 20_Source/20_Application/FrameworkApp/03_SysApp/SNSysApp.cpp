#include "SNSysApp.h"


SNSysApp::SNSysApp()
{
	SetSceneNum(15);
	// TransCode        0   1   2   3
	SetScene(&Startup,  1, -1, -1, -1);	// 0 スタートアップ
	SetScene(&Title,    7, -1,  4,  3); // 1 オープニング
	SetScene(&Title,    7, -1,  1,  3);	// 2 仮：ロード画面
	SetScene(&PreClose, 1, -1, -1, -1); // 3 終了確認(オープニング)
	SetScene(&Config,   1,  5,  6,  3);	// 4 システム設定(オープニング)
	SetScene(&Config,   4, -1, -1,  3);	// 5 仮：ゲームパッド割り当て(オープニング)
	SetScene(&Config,   4, -1, -1,  3);	// 6 仮：キーボード割り当て(オープニング)
	SetScene(&Idle,     9, -1, -1,  8);	// 7 アイドル
	SetScene(&PreClose, 7, -1, -1, -1); // 8 終了確認(アイドル)
	SetScene(&Config,   7, 10, 11,  8);	// 9 システム設定(アイドル)
	SetScene(&Config,   9, -1, -1,  8);	// 10 仮：ゲームパッド割り当て(アイドル)
	SetScene(&Config,   9, -1, -1,  8);	// 11 仮：キーボード割り当て(アイドル)

	return;
}

SNSysApp::~SNSysApp()
{
	return;
}
