# libspawn
spawn*() for elf2x68k

Project libc group の libc 由来の spawn 関数群を elf2x68k で動くようにしてみました。  
オリジナル同様に HUPAIR 対応です。

## ビルド
ローカルで make すると、以下のファイルが生成されます
* libspawn.a
* test1.x : 実際にspawn*()を使用するテストプログラムです。呼び出しているプログラムはソースコードを確認してください。
* test2.x : argv[1]の内容を表示する HUPAIR 対応のテストプログラムで test1.x から呼び出します。

## 使い方
libspawn.a と spawn.h を使いたいプロジェクトのディレクトリにコピーして使用してください。  
elf2x68kの既存のヘッダファイルと衝突するシンボルがある場合は spawn.h の定義をコメントアウトするなどして調整してください。  
以下の関数を実装しています。使い方は libcの同名の関数と同じです。  
 * spawnv()
 * spawnve()
 * spawnvp()
 * spawnl()
 * spawnle()
 * spawnlp()
 * ( spawnvpe() は spawnve() になるように#defineで定義されています )


### 子プロセス用環境変数領域の予備マージン設定

Human68k のプロセス実行では、子プロセス側で新たに環境変数を追加・変更（setenv / set 等）する場合、親プロセスが確保した環境エリアのサイズ内に収まる必要があります。
本ライブラリでは、子プロセスへ渡す環境エリアの末尾に予備領域（マージン）を確保する機能を備えています（マージンサイズ未設定時のデフォルト: 256 バイト）。
マージンサイズは、以下のいずれかの方法で変更できます（0 を指定するとマージンなし、最大 65536 バイトまで指定可能）。
1. 環境変数 envmargin または ENVMARGIN に数値を設定する
	• spawnl(), spawnlp(), spawnv(), spawnvp() を使用する場合、親プロセスの環境変数（environ）に設定された envmargin（または ENVMARGIN）の値が参照されます（両方存在する場合は envmargin が優先）。
	• 例: set ENVMARGIN=1024
2. spawnle() / spawnve()（および spawnvpe()）の最後の引数（envp）に envmargin / ENVMARGIN を含めて渡す
	• 独自の環境変数配列 envp を渡す関数では、親の environ ではなく 引数 envp で渡すエリア内に含まれる envmargin / ENVMARGIN が参照されます。
	• シェル等の実装で子プロセス用の環境を独自に構築している場合は、envp 配列の中に "envmargin=1024" のようなエントリを含めて渡してください。

## 注意点
libc の spawn() と比較して以下の点を変更しています。  
 * libc のシグナル機構には非対応です
 * libc の spawn は標準入出力のファイルハンドルを保存・復帰するコードが含まれていますが本ライブラリではコメントアウトしてビルドしています。
 * elf2x68k の gccで -O2/-Os/-O0 のいずれでライブラリを再構成しても動くことを確認済みです

## ライセンスについて
Project libc group のライセンスに従いますのでソース改編も含めて自由に利用できます。詳細は README_libc を参照してください。  

## 謝辞
 * envmarginの件は TcbnErik (@kg68k) 氏のX上での発言を参考に実装しました。感謝いたします。
