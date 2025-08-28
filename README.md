# 概要
ネットワークを経由し別のコンピューター上でチートを「実行」する。  
若干リスクはあるが(KVM)DMA使用時のFuserのチープな代替として使えそう？

## 特徴
- 作りかけ
- 実用可能なパフォーマンス

## 用途
- Fuserの代替として
- Moonlight等のオーバーレイウィンドウとして

## 実行
必要なライブラリは全て揃っているので、VisualStudioでビルドすれば普通に動くはずです。  
https://learn.microsoft.com/ja-jp/cpp/build/vscpp-step-0-installation?view=msvc-170

## 使用したライブラリ
* Microsoft - SimpleMath  
https://github.com/microsoft/DirectXTK  
* ocornut - ImGui  
https://github.com/ocornut/imgui
* nlohmann - json  
https://github.com/nlohmann/json  
* a2x - cs2-dumper  
https://github.com/a2x/cs2-dumper

## 免責事項
このプロジェクトは学習や研究・教育用としてアップロードされました。  
これらの用途以外で使用した場合に発生した如何なる損害についても、製作者は一切の責任を負いません。