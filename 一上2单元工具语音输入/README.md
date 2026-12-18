# 语音输入助手

一年级上册第二单元《我们自己》 · [打开工具页面](./) · [单元目录](../#book-1-up/unit-2)

课前按需要下载一个助手，双击运行，然后打开课件。无需安装助手，不用配置密钥。Windows 10 / 11 x64 版。

| 课堂用途 | 下载 | 语音输入方式 |
| --- | --- | --- |
| 记一个词、一句话或简短心愿 | [Windows 听写悬浮助手](./WindowsMic.exe) | 点文字框，再点顶部蓝色话筒，等系统聆听。说完点系统语音面板的话筒停止。也可以按 Win + H。 |
| 记录较长的发言并整理 | [微信输入法悬浮助手](./WeTypeMic.exe) | 先配置微信输入法。点文字框，再点顶部绿色话筒开始，再点结束。输入法提供「文字整理」时可点选，并检查原意。 |

[两款助手与使用说明打包下载](./VoiceBar-Windows.zip) · [时间胶囊专用听写包](./TimeCapsule-Windows.zip)

## 微信输入法准备

1. 从[微信输入法官网](https://z.weixin.qq.com/)下载 Windows 版，安装后按 Win + 空格切到微信输入法。
2. 在「设置 → 语音输入」里找到「开启和结束语音输入」，把快捷键设为右 Alt + 空格。注意区分左右 Alt 键和长按模式。绿色助手固定发送这组按键。
3. 试着在文字框里按一次开始、再按一次结束。若出现窗口菜单，请按 Esc 并检查输入法和快捷键是否匹配。

## 在大屏上使用

两个助手各自独立，同一时间只显示一个。悬浮条出现在当前显示器顶部，拖动左端六点可以移动。换工具前先停止听写，点悬浮条右侧 × 退出。普通浏览器全屏可用置顶窗口，独占全屏、受保护桌面和设备管控策略可能限制操作。两款文件均未签名，学校电脑不允许运行时可直接用对应的键盘快捷键。

课件没有文字框时，可用右上角「课堂记录板」记录、复制和导出 TXT。页面不自动保存。听写由 Windows 或微信输入法处理，需要联网及麦克风。请勿口述学生姓名、身体数据等个人信息。助手不会获取录音、剪贴板或课件内容。参考 [Microsoft 语音键入说明](https://support.microsoft.com/zh-cn/accessibility/windows/use-voice-typing-to-talk-instead-of-type-on-your-pc)。

## 源码与校验

[Win32 源码](./src/VoiceBar.c) · [构建脚本](./src/build.sh) · [编译设置](./src/compile.sh)

在 Linux x86_64、GCC 14 和 GNU Binutils 2.44 下，进入 src 后执行 `bash build.sh`。构建的 VoiceBar-Windows.exe 和 VoiceBar-WeType.exe 分别对应页面的 WindowsMic.exe 和 WeTypeMic.exe。已做两条快捷键的模拟测试和可执行文件结构检查，尚未在 Windows 大屏实测。

```text
daedfb740b7e7136ccd51ce0fe2417b13882a238df364e15f2eaa357547b26fa  WindowsMic.exe
a850941c8fbb17fd5b68fa2eaf4795360fe696f479145cc91778d8f356d8693e  WeTypeMic.exe
7a8b8292a50fa07345c6ccac6e470e1994b743a8f5ba5eb6b2416b3779989596  VoiceBar-Windows.zip
```
