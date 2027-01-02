<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>インストーラーを閉じますか?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>ここで選んだ内容は保存されず、ディスクは今の状態のまま変わりません。</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>エラー</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>インストールに失敗</translation>
        </message>
    </context>
    <context>
        <name>ChoicePage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1 is already installed on this disk. Installing it again replaces it, and everything else on the disk.</source>
            <translation>%1 はすでにこのディスクにインストールされています。もう一度インストールすると、それを含め、このディスク上のすべてが置き換えられます。</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>ブート ローダーのインストール先:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>スタートアップ パーティション:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>スワップなし</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 を %2 に置き換える</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>パーティションを置き換える</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>ディスク(&amp;D)</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>スワップ ファイル</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>このストレージデバイスにはすでにオペレーティングシステムがインストールされていますが、パーティションテーブル &lt;strong&gt;%1&lt;/strong&gt; は必要な &lt;strong&gt;%2&lt;/strong&gt; とは異なります。&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;このディスクの一部はライブ セッションで使用中のため、Wild OS では変更できません。別のディスクを選んでください。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;このディスクは動作していない RAID セットの一部のため、Wild OS では変更できません。別のディスクを選んでください。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>このコンピューターに %1 が見つかりましたが、その隣に %2 の領域を作ることができません。空き領域が足りないか、BitLocker でロックされている可能性があります。</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>このコンピューターにほかのシステムが見つかりましたが、その隣に %1 の領域を作ることができません。</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>%1 をどこにインストールしますか?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>別のシステム</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 と Windows プログラムには %2 が必要です。%1 の領域を増やすか、「使い方の設定」で Windows プログラムをオフにしてください。</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 とその中のすべてのファイルが消去されます。</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 とその中の %2 のファイルが消去されます。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 と Windows プログラム用に %2、あなたのファイル用に %3 が割り当てられます。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 用に %2、あなたのファイル用に %3 が割り当てられます。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 がディスク全体を使います。%2 とその中のすべてのファイルは消去されます。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 がディスク全体を使います。ほかのシステムとその中のすべてのファイルは消去されます。</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 には %2 が残ります。現在の使用量は %3 です。</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 には %2 が必要です。領域を増やしてください。</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>パーティションとそれぞれの用途を選びます。経験のある方向けです。</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>残しておきたいものは、先にコピーしてください。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>すでに入っている %1 とあなたのファイルを含め、ディスク上のすべてが消去されます。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>ディスク上のすべてが消去されます。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>%1 とその中のすべてのファイルとプログラムを含め、このディスク上のすべてが消去されます。残しておきたいものは、先にコピーしてください。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>%1 とその中の %2 のファイルとプログラムを含め、このディスク上のすべてが消去されます。残しておきたいものは、先にコピーしてください。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>このディスク上のすべてが消去されます。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>このディスク上のすべてが消去されます。残しておきたいものは、先にコピーしてください。</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>半分ずつ</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>%1 にどのくらい割り当てますか?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>現在使用中です。「ファイル」で取り出してから、インストーラーをもう一度起動してください。</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>より大きなボリュームの一部です。</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 を残して %2 を追加</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>ほかのシステムを残して %1 を追加</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Windows の空き領域が 40 GB になるまで使用できません。「この PC」をご覧ください。</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>「この PC」に表示されている Windows の設定を変更するまで使用できません。</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>このディスクのほかの内容は消去されません。</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>何も消去されません。</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>おすすめ、%1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ディスクを自分で設定する</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>最小、%1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>このディスクのシステムはここから起動します。</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>置き換えられないもの</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>この PC には %1 のディスクが 1 台あり、%2 が入っています。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>この PC には %1 のディスクが 1 台あり、ほかのシステムは入っていません。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>この PC には %1 のディスクが 1 台あり、ほかのシステムが入っています。</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>これは %1 のディスクで、%2 が入っています。</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>これは %1 のディスクで、ほかのシステムは入っていません。</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>これは %1 のディスクで、ほかのシステムが入っています。</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>この古い形式のディスク (MBR) には、%1 に必要な追加のパーティションを置く場所がありません。</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>小さすぎます。%1 には %2 が必要です。</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>ディスク全体を使う</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>%1 をどのパーティションと置き換えますか?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>パーティションを選ぶと、それが消去されて %1 が入ります。ほかのパーティションは残ります。</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>PC を起動するたびに、どちらを使うか選びます。何も消去されません。</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>このコンピュータは、%1 をインストールするための最小要件を満たしていません。&lt;br/&gt;インストールを続行できません。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>インストーラーはディスク '%1' にパーティションを作成できませんでした。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>インストーラーは %1 のパーティションテーブル作成に失敗しました。</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>インストーラーはパーティション %1 の削除に失敗しました。</translation>
        </message>
    </context>
    <context>
        <name>DiskEditorPage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1 MB</source>
            <extracomment>A size. MB as people write it: Mo in French, for instance.</extracomment>
            <translation>%1 MB</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is a file system such as Btrfs.</extracomment>
            <translation>%1、暗号化</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;スタートアップ パーティションを作る余地がありません。&lt;/b&gt; このディスクにはすでに 4 つのプライマリ パーティションがあります。1 つ削除するか、拡張パーティションの中のパーティションを使ってください。</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;消去されるもの: %1。&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>パーティションを追加</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS スタートアップ領域</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>用途を選択</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>削除</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>使用しない</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI スタートアップ ファイル</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI システム</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>暗号化</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>消去してフォーマット</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>この BIOS コンピューターで、Wild OS システム パーティションと一緒に作成されます。スタートアップ プログラムの一部がここに保存されます。</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Wild OS システム パーティションと一緒に作成されます。ディスク パスワードを入力する前にコンピューターが必要とするものが入るため、暗号化されることはありません。</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>新しいパーティションに必要</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>新しいパーティション</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>その他のパーティション (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ディスクを自分で設定する</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Windows と共有</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>サイズ</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>スワップ</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>すべての変更を元に戻す</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>システムと同じパスワードを使用します</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS スタートアップ ファイル</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS システム</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>新しいパーティションを %n 個作成します。</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows と Wild OS はどちらもここから起動します。Wild OS は自分の起動項目を追加するだけで、ほかは何も変更しません。</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows とそのファイルは今のまま残ります。</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows データ</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows 回復</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows 予約済み</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows スタートアップ ファイル</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>中身を消去して最初から始めます</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>あなたのファイル (ホーム)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>BIOS コンピューターで GPT から起動するため</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>%1 にマウント</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>Wild OS が認識できるファイル システムなし</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>未フォーマット</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>メモリがいっぱいのときに使用</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>メモリがいっぱいのときに使用、暗号化</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 使用中</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1、%2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>ディスクの各部分の用途を選んでください。</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>新しいパーティションの用途を選んでください。</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>空き領域</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>そのまま残す</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>新規</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Wild OS システム用に、ディスクの部分を 1 つ選んでください。</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>サイズ (GB)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>%1 の用途</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS のシステムには %1 が推奨されます。このままでも動作しますが、いっぱいになる可能性があります。</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>何も消去せず、新しいパーティションを %n 個作成します。</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>何も消去しません。</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows とそのファイルです。隣に領域を作るには、戻って「Windows を残して Wild OS を追加」を選びます。ここで削除すると消去されます。</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>インストーラーはディスク '%2' 上のパーティション %1 のフォーマットに失敗しました。</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>インストーラーは管理者権限で実行されていません。</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>十分なメモリがありません。少なくとも %1 GiB 必要です。</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>空き容量が十分ではありません。少なくとも %1 GiB 必要です。</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>インストールのヘルプ</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>インストールには約 10 分かかります。最後の手順で「インストール」を押すまでディスクは何も変更されないので、先にひととおり見て回れます。</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>言語とキーボード</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>キーに印字されている配列を選び、入力欄で試してください。ほかの何よりも先に入力するディスク パスワードに関わるため、大切な設定です。</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>この PC</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>このコンピューターを確認します。黄色の印は、Wild OS を Windows と並べて使う前に Windows で変更が必要な設定です。Windows を置き換える場合は、どれも変更不要です。</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>使い方の設定</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>この PC の使い方についていくつか質問します。スキップした項目は、後から「設定」でセットアップできます。</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>インストール先</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Windows を残してディスクを共有するか、置き換えるか、パーティションを自分で設定します。</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>ディスク パスワード</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>コンピューターの電源が切れている間、すべてをロックします。回復キーは、パスワードを忘れたときのための予備の手段です。</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>インストール後</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>コンピューターが再起動すると、Wild OS が地域、Wi-Fi、アカウントについて確認します。Windows からファイルを取り込むこともできます。</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>どれを選べばよいですか?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Windows を残して Wild OS を追加</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>今でもときどき Windows が必要な方に最適です。両方がディスクに残り、電源を入れるたびにどちらを起動するか選びます。Windows のファイルは残り、Wild OS に割り当てる領域は Windows の空き領域から取られます。</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Windows を Wild OS に置き換え</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>もう Windows を使わない方に最適です。ディスク上のすべてが消去されるので、先にファイルを USB ドライブかオンライン ストレージにコピーしてください。Wild OS がディスク全体を使います。</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>パーティションを置き換える</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Wild OS 用のパーティションをすでに作ってある場合や、別のシステムと置き換えたい場合に最適です。パーティションを 1 つ選ぶと、それだけが消去されます。Wild OS に必要なものはすべてその中に入ります。</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ディスクを自分で設定する</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>パーティションに詳しい方向けです。ディスクの各部分の用途、サイズ、暗号化するかどうかを決めます。</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>仮想化をオンにする</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows プログラムは、プロセッサの仮想化機能を必要とする Windows の中で動きます。これは PC のファームウェア (ほかの何よりも先に表示されるメニュー) にある設定です。オンにしても、ほかは何も変わりません。</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>設定の名前</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x、Intel Virtualization Technology、AMD-V、SVM Mode のいずれかです。通常は Advanced、CPU Configuration、Security の下にあります。</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>コンピューターを再起動します。起動中に、Setup または BIOS 用として表示されるキーを押します。多くは F2、Delete、F10、Esc です。</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>仮想化の設定を見つけて、Enabled (有効) にします。</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>保存して終了し (通常は F10)、このインストーラーをもう一度起動します。</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>インストーラーを UEFI モードで起動する</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>このインストーラーは、従来の方式 (レガシ BIOS モード) で起動されました。Wild OS はこのままでも問題なくインストールできますが、アンチチートを使うゲームには、新しい方式の UEFI で起動し、Secure Boot を使う PC が必要です。</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>USB メモリを挿したままコンピューターを再起動します。起動中に、ブート メニューのキーを押します。多くは F12、F11、F8、Esc です。</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>USB メモリの項目のうち、UEFI で始まるものを選びます。</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>UEFI の項目がない場合は、ファームウェア設定を開き (多くは F2 か Delete)、CSM または Legacy サポートをオフにして保存し、もう一度試してください。</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Windows で BitLocker を一時的に中断する</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker は Windows に備わっているドライブ暗号化です。オンの間は、Windows の外から Windows ドライブを安全に縮小できません。Wild OS の領域はこの縮小によって作られます。中断は Windows が次に再起動するまで続き、その後 Windows が自動的にオンに戻します。</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>始める前に</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Microsoft アカウントのパスワードがわかること、または BitLocker 回復キーが手元にあることを確認してください。Windows から求められることがあります。</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>コンピューターを再起動して Windows を起動します。</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>「設定」を開き、「プライバシーとセキュリティ」、「デバイスの暗号化」の順に選びます。エディションによっては、代わりにスタート メニューで「BitLocker の管理」を検索します。</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>「保護の中断」を選ぶか、「デバイスの暗号化」をオフにして、確定します。</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Windows から再起動してそのままこのインストーラーに戻り、「再確認」を押します。</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Windows の高速スタートアップをオフにする</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>高速スタートアップは Windows の設定です。シャットダウンしても Windows は実際には終了せず、自身の状態をディスクに保存して、Windows ドライブを使用中のままにします。その状態で別のシステムからドライブを変更すると、ファイルが失われたり壊れたりすることがあります。高速スタートアップをオフにすると、Windows の起動は数秒遅くなりますが、正しくシャットダウンされます。</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Windows を起動して「コントロール パネル」を開き、「ハードウェアとサウンド」、「電源オプション」の順に選びます。</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>左側の「電源ボタンの動作を選択する」を選びます。</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>「現在利用可能ではない設定を変更します」を選びます。</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>「高速スタートアップを有効にする」のチェックを外し、「変更の保存」を押します。</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Windows をシャットダウンし、このインストーラーをもう一度起動して「再確認」を押します。</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Windows を完全にシャットダウンする</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>前回 Windows のシャットダウンが完了しなかったため、ドライブが使用中として記録されています。正しくシャットダウンすると解消します。</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Windows を起動してサインインします。</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Shift キーを押しながら、スタート メニューで「シャットダウン」を選びます。</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>このインストーラーをもう一度起動して「再確認」を押します。</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Windows で領域を空ける</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS には 40 GB が必要で、Windows ドライブの空き領域から取られます。Windows がすでに使っている分はそのまま残ります。</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Windows を起動して「設定」を開き、「システム」、「ストレージ」の順に選びます。</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>「クリーンアップ対象候補」を使い、ごみ箱を空にして、動画などの大きなファイルを別のドライブに移します。</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>空き領域が 45 GB 以上になったら、このインストーラーをもう一度起動して「再確認」を押します。</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>ディスク パスワードについて</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS はディスクのうち自分の部分を暗号化します。ディスク パスワードか回復キーがなければ、ディスクを取り出した人でも中身を読むことはできません。</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>回復キー</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>ディスクのロックを解除するもう 1 つの方法です。インストールの最後に USB メモリに保存するか書き留めて、このコンピューターとは別の場所に保管してください。</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>暗号化しない場合</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>起動は少し速くなりますが、あなたのコンピューターを手にした人は誰でもファイルを読めます。</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>インストーラーのログ</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>閉じる</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB ドライブ</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>そのドライブを開けませんでした。別のドライブを試してください。</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS 回復キー</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Wild OS をインストールしたコンピューターのディスク パスワードを忘れた場合に、このキーでディスクのロックを解除できます。そのコンピューターとは別の場所に保管してください。</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>そのドライブにキーを書き込めませんでした。別のドライブを試してください。</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>ライセンスのコピーを保存</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>テキスト ファイル (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>ライセンス ファイルを読み取れませんでした。</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>そこにはライセンスを保存できませんでした。別のフォルダーかドライブを試してください。</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU 一般公衆ライセンス</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU 一般公衆ライセンス、バージョン 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>バージョン 3、2007 年 6 月 29 日</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>変更を加えていない全文です。英語のみです。</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>このシステムにライセンス ファイルがありません。GNU 一般公衆ライセンスは gnu.org/licenses/gpl-3.0 にあります。</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>第 15 条と第 16 条が保証と責任について定めています。コピーは Wild OS と一緒にインストールされます。</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>コピーを保存</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>閉じる</translation>
        </message>
    </context>
    <context>
        <name>PartitionSplitterWidget</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>Space kept for %1</source>
            <extracomment>The name of a slider, for a screen reader. %1 is the other system (Windows).</extracomment>
            <translation>%1 用に残す領域</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>システム情報を収集しています…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>新しいパーティションはどれも暗号化できません。戻って暗号化をオフにするか、新しい Wild OS システム パーティションを作成してください。</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Wild OS をインストールできるディスクがありません。</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>ディスクをロックするためのディスク パスワードがありません。</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
出力:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
コマンドから出力するものがありませんでした。</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>ジョブ呼び出しにおける不正なパラメータ</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>コマンド &lt;i&gt;%1&lt;/i&gt; がクラッシュしました。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>コマンド&lt;i&gt;%1&lt;/i&gt;  は %2 秒以内に完了できませんでした。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>コマンド &lt;i&gt;%1&lt;/i&gt; の起動に失敗しました。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>コマンド &lt;i&gt;%1&lt;/i&gt; が終了コード %2 で終了しました。</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>外部コマンドがクラッシュしました。</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>外部コマンドの終了に失敗しました。</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>外部コマンドの起動に失敗しました。</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>外部のコマンドがエラーで停止しました。</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>コマンドが起動する際に内部エラーが発生しました。</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>このディスク</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>インストーラーが、ディスク '%2' でのパーティション %1 のリサイズに失敗しました。</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>インストーラーはパーティション %1 上のフラグの設定に失敗しました。</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>手順を見る</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>この PC はまだ何も変更されていません。</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>まだ何も変更されていません。</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>確認中</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>再確認</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>戻る</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>インストール</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>続行</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>今すぐ再起動</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>インストーラーを閉じる</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>これらを変更しなくても、Windows を置き換えることはできます。</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>インストール後すぐに Windows をセットアップするには、Microsoft の条項に同意してください。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>後から行う場合は、「設定」の「Windows アプリ」にあります。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>後から行う場合は、「設定」の「ゲーム」にあります。</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>後から追加する場合は、Store にあります。</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>最後の手順まで、ディスクは何も変更されません。</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>アカウントは再起動後に作成します。</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>このまま実行しておいて、後で戻ってきてもかまいません。</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>続けるには、キーを保存するか書き留めてください。</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>最初から再生</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>続けるには、新しい USB メモリを作成してください。</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>インストール先</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>インストール</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Wild OS のインストール</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>選び方のヘルプ</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>ヘルプを表示</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>デバッグ情報</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>インストーラーを閉じる</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>使い方の設定</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows プログラム</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>ゲーム</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>アプリ</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>質問</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>言語とキーボード</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>条項</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>この PC</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>ディスク パスワード</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows が BitLocker を使用しています</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows の高速スタートアップがオンです</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>セキュア ブートがオンです</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>バッテリーで動作中</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>インストールする前にコンピューターを電源に接続してください。途中でバッテリーが切れると、Wild OS は起動しません。</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>電源に接続済み</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows が完全にシャットダウンされていません</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>十分な空き領域があります</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows (C:) に %1 GB の空きがあります。Wild OS には 40 GB が必要です。</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>セキュア ブートがオフです</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS はどちらでも動作します。変更する必要はありません。</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS はこの方式でもインストールできます。変更するものはありません。</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) の空きがほとんどありません</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows の空き領域は %1 GB です。Wild OS を Windows と並べて入れるには、そのうち 40 GB が必要です。</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1 GB のディスクには十分な領域があります。Wild OS には 40 GB が必要です。</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>空き領域が足りません</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS には 40 GB 以上のディスクが必要です。ここにある最も大きなディスクは %1 GB です。</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows 独自のドライブ暗号化です。ドライブを小さくできるように、Windows で中断してください。</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows を半分スリープした状態に保つ機能です。別のシステムから開いたファイルが壊れることがあります。</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS はこの機能に対応しているので、オンのままにしてください。</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>インストールが終わるまで、電源につないだままにしてください。</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>ドライブがまだ使用中と記録されているため、小さくできません。先に Windows を正しくシャットダウンしてください。</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>この PC はレガシ BIOS モードで起動します</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>この USB メモリは破損しています</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>一部のファイルを読み取れないため、このままではインストールに失敗します。Wild OS をもう一度ダウンロードして、新しい USB メモリを作成してください。</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>ファイルを保護する</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>ディスク パスワード</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>短すぎます</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>弱い</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>普通</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>良い</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>強い</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>もう一度入力</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>パスワードが一致しています</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>パスワードがまだ一致していません</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>回復キーを作成する</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS はディスクのうち自分の部分を、PC の起動時に毎回入力するパスワードでロックします。</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>このディスクを暗号化する</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>推奨。パスワードがなければ、ディスクの中身は誰にも読めません。</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>この PC を手にした人や、ディスクを取り出した人は、誰でもあなたのファイルを読めます。</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>8 文字以上にしてください。</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>パスワードを忘れたときのための予備の手段です。最後に保存するか書き留めます。</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>パスワードと回復キーの両方をなくすと、誰もファイルを取り戻せません。私たちにもできません。</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>パスワードをなくすと、誰もファイルを取り戻せません。私たちにもできません。</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>後から暗号化をオンにするには、インストールし直すしかありません。</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS がインストールされました</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>あなたの回復キー</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>USB メモリに保存</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>書き留めました</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>再検索</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>回復キーを追加できなかったため、ディスクのロックを解除できるのはディスク パスワードだけです。</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>インストールが完了しませんでした</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>再起動の前に 1 つだけ。このキーは、この PC とは別の場所に保管してください。</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>今すぐ再起動してください。次に、アカウントを作成して Wi-Fi に接続します。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>USB メモリを取り外してから再起動してください。次に、アカウントを作成し、Wi-Fi に接続して、ファイルを取り込みます。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>USB メモリを取り外してから再起動してください。次に、アカウントを作成して Wi-Fi に接続します。</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>パスワードを忘れたときに、このキーでディスクのロックを解除できます。表示されるのは今回だけです。</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1、接続済み</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>ここに保存</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB メモリが見つかりません</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Wild OS が入っているものとは別の USB メモリを挿して、「再検索」を押してください。</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>回復キーを書き留めました。</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>回復キーを USB メモリに保存しました。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>PC の起動時に、Wild OS か Windows を選ぶメニューが表示されます。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>PC の起動時に、Wild OS かもう 1 つのシステムを選ぶメニューが表示されます。</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>ディスクの準備中に停止しました。スタートアップ メニューには何も追加されていません。</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>パスワードでディスクをロックしている途中で停止しました。スタートアップ メニューには何も追加されていません。</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>システム ファイルのコピー中に停止しました。スタートアップ メニューには何も追加されていません。</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>選択内容の適用中に停止しました。スタートアップ メニューには何も追加されていません。</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>スタートアップ メニューの設定中に停止しました。</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>問題の内容</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>対処方法</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>別の USB ポートを使うか、別のコンピューターで USB メモリを作り直してから、最初からやり直してください。</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>最初からやり直してください。同じところで停止する場合は、wildos.io でログを送って助けを求めてください。</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>すべての詳細</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>このセッションのホームフォルダーに installation.log として保存されています。</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>ログには、インストーラーが行ったことが順を追って記録されています。</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>ログを開く</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>ライセンスに同意していません</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS は、最初のページのチェック ボックスをオンにした場合にのみインストールされます。このコンピューターは何も変更されていません。</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>回復キーを追加できませんでした</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>キーを追加する前に、ディスク パスワードまたは回復キーがインストーラーから失われました。</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>キーを追加する暗号化パーティションが見つかりませんでした。</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup は {} にキーを追加できませんでした: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Wild OS のインストール</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>システム インストーラー</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>このコンピューターに Wild OS をインストールします</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>インストール;インストーラー;calamares;セットアップ;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>レイアウトを検索</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>「%1」に一致するレイアウトはありません</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>言語とキーボードを選んでください</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS は今から、そしてインストール後もこの設定を使います。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>言語</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>言語を検索</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>「%1」に一致する言語はありません</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>キーボード</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>キーを試す</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>文字や記号をいくつか入力してください (例: %1)</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>ディスク パスワードはこのキーボードで入力します。パスワードに使う記号を確認してください。</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>無保証の自由なソフトウェア</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>自由に使用、コピー、変更、共有できます</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>現状のまま、無保証で提供されます</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Wild OS がこの PC で動作すること、特定の用途に適していること、不具合がないことは、誰も保証しません。</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>作成者は責任を負いません</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>続ける前にバックアップしてください</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>インストールするとディスクが変更されます。失うと困るものは、先に安全な場所へコピーしてください。</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>ライセンス全文を読む</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS は無料のオープン ソースです。インストールする前に、その意味をご確認ください。</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>GNU General Public License バージョン 3 以降で公開されています。料金もアカウントも不要です。</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>ファイルや作業内容が失われたり、PC が起動しなくなったりしても、法律で認められる範囲で、プロジェクトとその貢献者は責任を負いません。</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Wild OS が無保証であること、および自己責任でインストールすることに同意します。</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>その他のソフトウェアには、それぞれの条項が適用されます。Brave、ハードウェア ドライバー、Store から追加したものなどです。Windows プログラムには、ご自身の Windows ライセンスと Microsoft の条項への同意が必要です。</translation>
        </message>
    </context>
    <context>
        <name>setup</name>
        <message>
            <source>Write</source>
            <translation>Write</translation>
        </message>
        <message>
            <source>Tables</source>
            <translation>Tables</translation>
        </message>
        <message>
            <source>Slides</source>
            <translation>Slides</translation>
        </message>
        <message>
            <source>Mail and Calendar</source>
            <translation>メールとカレンダー</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>メモ</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>使い方の設定</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows プログラム</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>ゲーム</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>アプリ</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>本物の Windows が見えないところで動きます。Windows のプログラムは、ほかのアプリと同じようにスタートに表示されます。</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>ゲームの入手先を選んでください。Wild OS がそれらをインストールし、必要な機能をオンにします。</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Windows プログラムを使いますか?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>この PC のメモリは %1 GB です。この機能には 8 GB 必要なため、ここではオンにできません。</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>ゲームをしますか?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>この PC で Steam を使えるようにします。ほとんどの Windows ゲームは、Windows がなくてもここで動きます。</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>自分で選びます</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>どのブラウザーを使いますか?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wild OS をどのように動かしますか?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>フル機能</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>ガラス効果、アニメーション、ウィジェットを、速さを保ちながら使えます。メモリが 8 GB 以上の PC に最適です。</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>メモリ節約</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>バックグラウンドの動作を減らし、使っていないメモリを圧縮します。古い PC に最適です。</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>この PC で使えますか?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>メモリ</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>この PC は %1 GB です。8 GB 必要です。</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>仮想化</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>オンになっています。</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>この PC のファームウェアでオフになっています。先にオンにする必要があります。1 分ほどで済みます。</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows ライセンス</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>この PC には Windows 11 Pro が付属していたため、そのライセンスを使います。何も購入する必要はありません。</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>この PC には Windows Home が付属していました。セットアップ中に Windows 11 Pro のキーの入力を求められます。</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>この PC には Windows ライセンスが付属していたため、それを使います。Windows Home のライセンスの場合は、セットアップ中に Windows 11 Pro のキーの入力を求められます。</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>選択内容</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windows が使えるメモリ</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Windows プログラムを開いている間だけ使います</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>セットアップする時期</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>バックグラウンドで約 35 分かかります。その間も PC を使えます</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>インストール後すぐ</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>後で自分で始める</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>%1 に関する Microsoft のライセンス条項に同意します</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>最大のストアです。ここにあるほとんどの Windows ゲームは、そのまま動きます。</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games と GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Heroic アプリで、両方を 1 か所から使えます。</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>新しい方式で起動</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>従来の方式で起動</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>このインストーラーは UEFI モードで起動されました。</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>セキュア ブート</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>オフになっています。インストール後に、オンにする手順を Wild OS が案内します。</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>セキュリティ チップ</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>この PC には TPM 2.0 チップがあります。</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>これらのゲームには TPM 2.0 チップが必要ですが、この PC にはありません。</translation>
        </message>
        <message>
            <source>No</source>
            <translation>いいえ</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>はい</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>ドキュメント</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>スプレッドシート</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>プレゼンテーション</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>メール、予定、連絡先、タスク</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>ちょっとしたメモとリスト</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>質問は 5 つです。どの回答も、後から「設定」で変更できます。</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>不要なものはオフにしてください。どれも Store からいつでも入手できます。</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Microsoft Office などを、バックグラウンドで動く本物の Windows で使えます。45 GB のディスク領域と Windows 11 Pro のライセンスが必要です。</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Wild OS のオフィス アプリを使いますか?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write、Tables、Slides、メールとカレンダー、メモです。ミュージック、ビデオ、PDF、Capture はどちらの場合も入ります。</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>すべて</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>なし</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave は最初から入っていて、広告とトラッカーをブロックします。</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 は最初のサインイン時にインストールされ、既定のブラウザーになります。</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>この PC では見つかりませんでした。セットアップ中に Windows 11 Pro のキーの入力を求められます。</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Microsoft の条項を読む</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>アンチチートを使うオンライン ゲーム</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>改ざんされていないことを証明できる PC でしか起動しないゲームもあります。そのための準備をします。</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>この PC はアンチチートに対応できますか?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>レガシ モードではアンチチートは動作しません。先にインストーラーを UEFI モードで起動し直してください。</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steam や多くのゲームに必要な 32 ビットのサポートは、自動的にオンになります。</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>ディスクの準備</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>ディスクを準備しています</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>暗号化</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>パスワードでディスクをロックしています</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>システム ファイル</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>システム ファイルをコピーしています</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>設定</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>スタートアップ メニュー</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>スタートアップ メニューを設定しています</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>この手順を続けています。コンピューターによっては、ここで数分かかります。</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>この手順を続けています (これまでに %n 分)。コンピューターによっては、ここで数分かかります。</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Wild OS をインストールしています</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>約 10 分かかります。このままにして、後で戻ってきても大丈夫です。</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>仕上げ</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>残り時間を計算しています</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>残り約 1 分</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>残り約 %n 分</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>インストールの進行状況</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>オフ</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>完了</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>実行中</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>最後</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>次</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>言語、キーボード、選択内容を適用しています</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>すべてはここから</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Windows キーを押して入力してみてください。スタートがこの PC のアプリ、ファイル、設定を見つけます。入力した内容が PC の外に出ることはありません。</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>メールとカレンダーを内蔵</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>メール アカウントを一度追加すれば、メッセージ、予定、連絡先が 1 か所にまとまります。</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>今あるファイルを開く</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables、Write、Slides は、Excel、Word、PowerPoint のファイルを開いて保存できます。</translation>
        </message>
    </context>
    <context>
        <name>summaryq</name>
        <message>
            <source>%1, %2</source>
            <extracomment>The name of a disk and its size.</extracomment>
            <translation>%1 (%2)</translation>
        </message>
        <message>
            <source>Ready to install</source>
            <translation>インストールの準備完了</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1、暗号化なし</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>場所</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>もう 1 つのシステム</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>消去されるもの</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>なし</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>このディスク上のすべて</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>変更</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>アンチチート</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows プログラム</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 と、5 つのオフィス アプリのうち %2 個</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>付属アプリ</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>サインイン後</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1 (バックグラウンドでセットアップ)</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>ほかにセットアップするものはありません</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>これが、ディスクに変更が加わる前の最後の手順です。</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1、オフィス アプリなし</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 とすべてのオフィス アプリ</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1、メモリ節約</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1、フル機能</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Windows と並べてインストール (Windows は %1 に縮小)</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>もう 1 つのシステムと並べてインストール (そのシステムは %1 に縮小)</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>%1 と置き換え</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Windows と置き換え</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>ディスク全体</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>自分で設定したパーティション</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1、暗号化</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Windows と、そのすべてのファイルとプログラムを含みます。</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>もう 1 つのシステムと、そのすべてのファイルを含みます。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>言語</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1、%2 キーボード</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>約 10 分かかります。PC を電源につないだままにしてください。</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>このコンピューターを確認しています。</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>このコンピューターには Wild OS をインストールできません</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>この PC</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Wild OS を Windows と並べて使う前に、Windows で 1 か所変更が必要です。Windows を置き換える場合は変更不要です。</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Wild OS を Windows と並べて使う前に、Windows で 2 か所変更が必要です。Windows を置き換える場合は、どちらも変更不要です。</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Wild OS を Windows と並べて使う前に、Windows で 3 か所変更が必要です。Windows を置き換える場合は、どれも変更不要です。</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>確認が必要な項目が 1 つあります。</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Wild OS の準備はすべて整っています。</translation>
        </message>
    </context>
</TS>
