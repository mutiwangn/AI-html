# 语音输入助手

[打开工具与课堂记录板](./) · [Windows 通用语音包](./VoiceBar-Windows.zip)

适用于本单元各课的文字输入框。完整解压，双击「启动语音输入.cmd」，保留启动窗口。点课件文字框，再点蓝色悬浮按钮。等 Windows 显示正在聆听后说话，说完点系统麦克风停止。可拖动悬浮条左侧移动，点右侧关闭。课件没有文字框时，可在工具页的课堂记录板听写、复制或导出 TXT。

通用包内含可阅读的 C# 源码及启动脚本。使用 Windows 自带的 PowerShell 和 .NET Framework，不要求安装软件、管理员权限或密钥。悬浮按钮仅在点击时向前台窗口发送 Win + H，不读取文本、录制语音或连接网络。若设备限制运行脚本或全屏挡住悬浮条，在文字框中直接按 Win + H。

[《做个时间胶囊》一键听写版](./TimeCapsule-Windows.zip) 为可选的专用包。完整解压后双击「启动课件.cmd」。仅在这次启动的本机页面里，心愿栏的按钮可直接调起 Windows 听写。通用包可独立使用，无需同时运行两个包。

请先在教室大屏上确认简体中文输入、网络、麦克风和在线语音识别可用。识别由 Windows 在线处理，避免口述学生姓名等个人信息。记录板不自动存档，请在关闭前保存。详见 [Microsoft 语音键入说明](https://support.microsoft.com/zh-cn/accessibility/windows/use-voice-typing-to-talk-instead-of-type-on-your-pc)。
