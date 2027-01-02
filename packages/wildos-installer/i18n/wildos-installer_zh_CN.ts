<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>关闭安装程序？</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>你在这里选择的内容都不会保留，磁盘会保持原样。</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>错误</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>安装失败</translation>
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
            <translation>此磁盘上已安装 %1。再次安装会替换它，以及磁盘上的所有其他内容。</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>将启动加载程序安装到：</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>启动分区：</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>无 Swap 交换分区</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>将 %1 替换为 %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>替换一个分区</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>磁盘(&amp;D)</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>交换文件</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>此存储设备已经有操作系统，但是分区表 &lt;strong&gt;%1&lt;/strong&gt; 与所需的 &lt;strong&gt;%2&lt;/strong&gt; 不同。&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;实时会话正在使用此磁盘的一部分，因此 Wild OS 无法更改它。请选择其他磁盘。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;此磁盘属于一个未运行的 RAID 组，因此 Wild OS 无法更改它。请选择其他磁盘。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>我们在此电脑上找到了 %1，但无法在它旁边为 %2 腾出空间。可能是可用空间不足，或被 BitLocker 锁定。</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>我们在此电脑上找到了其他系统，但无法在它们旁边为 %1 腾出空间。</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>要将 %1 安装在哪里？</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>另一个系统</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 和 Windows 程序需要 %2。请为 %1 分配更多空间，或在“你的设置”中关闭 Windows 程序。</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 及其中的所有文件都会被清除。</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 及其中 %2 的文件都会被清除。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 自身和 Windows 程序使用 %2，你的文件使用 %3。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 自身使用 %2，你的文件使用 %3。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 使用整个磁盘。%2 及其中的所有文件都会被清除。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 使用整个磁盘。其他系统及其中的所有文件都会被清除。</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 保留 %2，目前已使用 %3。</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 需要 %2。请为它分配更多空间。</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>选择分区以及每个分区的用途。适合有经验的用户。</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>请先复制要保留的内容。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>磁盘上的所有内容都会被清除，包括已有的 %1 和你的文件。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>磁盘上的所有内容都会被清除。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>此磁盘上的所有内容都会被清除，包括 %1 及其中的所有文件和程序。请先复制要保留的内容。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>此磁盘上的所有内容都会被清除，包括 %1 及其中 %2 的文件和程序。请先复制要保留的内容。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>此磁盘上的所有内容都会被清除。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>此磁盘上的所有内容都会被清除。请先复制要保留的内容。</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>各占一半</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>要为 %1 分配多少空间？</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>正在使用中。请在“文件”中将其弹出，然后重新启动安装程序。</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>它是某个更大的卷的一部分。</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>保留 %1 并添加 %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>保留其他系统并添加 %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Windows 有 40 GB 可用空间后才能使用。请查看“这台电脑”。</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>更改“这台电脑”中列出的 Windows 设置后才能使用。</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>此磁盘上的其他内容不会被清除。</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>不会清除任何内容。</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>推荐，%1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行设置磁盘</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>最小，%1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>此磁盘上的系统从它启动。</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>以下分区无法替换</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>这台电脑有一个 %1 的磁盘，上面有 %2。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>这台电脑有一个 %1 的磁盘，上面没有其他系统。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>这台电脑有一个 %1 的磁盘，上面有其他系统。</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>这是一个 %1 的磁盘，上面有 %2。</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>这是一个 %1 的磁盘，上面没有其他系统。</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>这是一个 %1 的磁盘，上面有其他系统。</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>这种较旧的磁盘 (MBR) 没有位置容纳 %1 需要的额外分区。</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>太小。%1 需要 %2。</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>使用整个磁盘</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>%1 应该替换哪个分区？</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>由您选择分区。该分区会被清除，由 %1 取代，其他分区保持不变。</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>每次启动电脑时，你可以选择使用哪一个。不会清除任何内容。</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>此计算机不满足安装 %1 的最低需求。&lt;br/&gt; 安装无法继续。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>安装程序在磁盘“%1”创建分区失败。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>安装程序于 %1 创建分区表失败。</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>安装程序删除分区 %1 失败。</translation>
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
            <translation>%1，已加密</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;没有空间创建启动分区。&lt;/b&gt; 此磁盘已有四个主分区。请删除一个，或使用其扩展分区内的分区。</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;将清除：%1。&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>添加分区</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS 启动区域</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>选择用途</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>删除</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>不使用</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI 启动文件</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI 系统</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>加密</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>清除并格式化</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>在这台 BIOS 电脑上，随 Wild OS 系统分区一起创建。启动程序会将自身的一部分保存在这里。</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>随 Wild OS 系统分区一起创建。它包含输入磁盘密码之前电脑所需的内容，因此从不加密。</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>新分区所需</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>新分区</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>其他分区 (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行设置磁盘</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>与 Windows 共用</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>大小</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>交换空间</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>撤消所有更改</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>使用与系统相同的密码</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS 启动文件</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS 系统</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>将创建 %n 个新分区。</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows 和 Wild OS 都从这里启动。Wild OS 只添加自己的启动项，不更改其他任何内容。</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows 及其文件保持原样。</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows 数据</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows 恢复</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows 保留</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows 启动文件</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>清除其中的内容并重新开始</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>你的文件（主文件夹）</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>用于在 BIOS 电脑上从 GPT 启动</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>挂载于 %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>没有 Wild OS 能识别的文件系统</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>尚未格式化</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>内存已满时使用</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>内存已满时使用，已加密</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>已使用 %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1，%2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>选择磁盘每个部分的用途。</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>选择新分区的用途。</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>可用空间</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>保持原样</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>新分区</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>为 Wild OS 系统选择磁盘的一个部分。</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>大小 (GB)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>%1 的用途</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS 希望系统有 %1。现在这样也能用，但空间可能会用完。</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>不会清除任何内容，将创建 %n 个新分区。</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>不会清除任何内容。</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows 及其文件。若要在它旁边腾出空间，请返回并选择“保留 Windows 并添加 Wild OS”；若要清除它，请在这里将其删除。</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>安装程序格式化磁盘“%2”上的分区 %1 失败。</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>安装器未以管理员权限运行</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>系统没有足够的内存。至少需要 %1 GiB。</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>没有足够的磁盘空间。至少需要 %1 GiB。</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>安装帮助</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>安装大约需要 10 分钟。在最后一步按下“安装”之前，磁盘上的任何内容都不会更改，因此你可以先四处看看。</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>语言和键盘</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>选择与按键印字一致的布局，并在输入框中试用。这会影响磁盘密码，而你需要在加载其他任何内容之前输入该密码。</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>这台电脑</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>检查这台电脑。琥珀色标记表示需要先在 Windows 中更改的设置，之后 Wild OS 才能与它并存。如果替换 Windows，则都不需要更改。</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>你的设置</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>几个关于你将如何使用这台电脑的问题。跳过的内容以后可以在“设置”中设置。</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>安装位置</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>保留 Windows 并共用磁盘、替换 Windows，或自行设置分区。</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁盘密码</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>电脑关机时锁定所有内容。恢复密钥是备用的解锁方式，以防你忘记密码。</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>安装之后</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>电脑重启后，Wild OS 会询问你的区域、Wi-Fi 和账户，还可以从 Windows 中带来你的文件。</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>哪种方式适合我？</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>保留 Windows 并添加 Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>如果你偶尔还需要 Windows，这是最佳选择。两者都保留在磁盘上，每次开机时由你选择启动哪一个。Windows 会保留其文件，分配给 Wild OS 的空间来自 Windows 的可用空间。</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>用 Wild OS 替换 Windows</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>如果你不再使用 Windows，这是最佳选择。磁盘上的所有内容都会被清除，因此请先将文件复制到 USB 驱动器或在线存储。Wild OS 将使用整个磁盘。</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>替换一个分区</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>如果您已经为 Wild OS 建好了分区，或想用它取代另一个系统，这是最佳选择。您选择一个分区，只有该分区会被清除。Wild OS 需要的一切都放在其中。</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行设置磁盘</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>适合了解分区的用户：决定磁盘每个部分的用途、大小以及是否加密。</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>开启虚拟化</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows 程序在一份 Windows 中运行，它需要处理器的虚拟化功能。这是电脑固件（即其他任何内容启动之前出现的菜单）中的一项设置。开启它不会改变其他任何内容。</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>它叫什么</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x、Intel Virtualization Technology、AMD-V 或 SVM Mode。它通常位于 Advanced、CPU Configuration 或 Security 下。</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>重启电脑。启动时，按屏幕上显示的 Setup 或 BIOS 键，通常是 F2、Delete、F10 或 Esc。</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>找到虚拟化设置，将其设为 Enabled（启用）。</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>保存并退出（通常按 F10），然后再次启动此安装程序。</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>以 UEFI 模式启动安装程序</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>此安装程序是以旧方式（传统 BIOS 模式）启动的。Wild OS 这样也能正常安装，但带有反作弊的游戏需要电脑以新方式（UEFI）启动，并开启 Secure Boot。</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>插着 U 盘重启电脑。启动时，按启动菜单键，通常是 F12、F11、F8 或 Esc。</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>选择 U 盘中以 UEFI 开头的那一项。</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>如果没有 UEFI 项，请打开固件设置（通常按 F2 或 Delete），关闭 CSM 或 Legacy 支持，保存后重试。</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>在 Windows 中暂停 BitLocker</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker 是 Windows 自带的驱动器加密功能。它开启时，Windows 之外的任何程序都无法安全地缩小 Windows 驱动器，而 Wild OS 正是通过缩小它来腾出空间。暂停状态会持续到 Windows 下次重启，之后 Windows 会自动将其重新打开。</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>开始之前</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>请确保你知道 Microsoft 账户密码，或持有 BitLocker 恢复密钥。Windows 可能会要求输入。</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>重启电脑并启动 Windows。</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>打开“设置”，然后依次选择“隐私和安全性”、“设备加密”。在某些版本上，请改为在“开始”菜单中搜索“管理 BitLocker”。</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>选择“暂停保护”（或关闭“设备加密”）并确认。</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>从 Windows 直接重启回到此安装程序，然后按“重新检查”。</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>在 Windows 中关闭快速启动</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>快速启动是一项 Windows 设置。关机时，Windows 并没有真正关闭：它会将自身状态保存到磁盘，并让 Windows 驱动器保持使用中状态。此时从其他系统更改该驱动器，可能会丢失或损坏文件。关闭快速启动后，Windows 的启动会慢几秒，但会正常关机。</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>启动 Windows 并打开“控制面板”，然后依次选择“硬件和声音”、“电源选项”。</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>选择左侧的“选择电源按钮的功能”。</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>选择“更改当前不可用的设置”。</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>取消勾选“启用快速启动”，然后按“保存修改”。</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>将 Windows 关机，再次启动此安装程序，然后按“重新检查”。</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>完全关闭 Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows 上次没有完成关机，因此其驱动器仍被标记为使用中。正常关机即可清除该标记。</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>启动 Windows 并登录。</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>按住 Shift 键，同时在“开始”菜单中选择“关机”。</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>再次启动此安装程序，然后按“重新检查”。</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>在 Windows 中腾出空间</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS 需要 40 GB，取自 Windows 驱动器上的可用空间。Windows 已使用的空间会保留。</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>启动 Windows 并打开“设置”，然后依次选择“系统”、“存储”。</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>使用“清理建议”，清空回收站，并将视频等大文件移到其他驱动器。</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>当可用空间至少有 45 GB 时，再次启动此安装程序，然后按“重新检查”。</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>关于磁盘密码</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS 会加密它在磁盘上使用的部分。没有磁盘密码或恢复密钥，其中的内容就无法读取，即使有人把磁盘拆下来也不行。</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>恢复密钥</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>解锁磁盘的另一种方式。请在安装结束时将它保存到 U 盘或抄写下来，并与此电脑分开存放。</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>不加密</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>启动会稍快一些，但任何拿到你电脑的人都能读取你的文件。</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>安装程序日志</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>关闭</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB 驱动器</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>无法打开该驱动器。请尝试其他驱动器。</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS 恢复密钥</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>如果忘记了安装 Wild OS 的电脑的磁盘密码，可以用此密钥解锁其磁盘。请将它存放在该电脑以外的地方。</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>无法将密钥写入该驱动器。请尝试其他驱动器。</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>保存许可证副本</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>文本文件 (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>无法读取许可证文件。</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>无法将许可证保存到该位置。请尝试其他文件夹或驱动器。</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU 通用公共许可证</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU 通用公共许可证，第 3 版</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>第 3 版，2007 年 6 月 29 日</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>完整且未经修改的全文。仅提供英文版。</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>此系统中缺少许可证文件。GNU 通用公共许可证位于 gnu.org/licenses/gpl-3.0。</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>第 15 条和第 16 条涉及担保和责任。副本会随 Wild OS 一起安装。</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>保存副本</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>关闭</translation>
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
            <translation>为 %1 保留的空间</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>正在收集系统信息 ...</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>新分区都无法加密。请返回并关闭加密，或新建一个 Wild OS 系统分区。</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>没有可以安装 Wild OS 的磁盘。</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>没有用于锁定磁盘的磁盘密码。</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
输出：
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
命令没有输出。</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>呼叫进程任务出现错误参数</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>命令 &lt;i&gt;%1&lt;/i&gt; 已崩溃。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>命令 &lt;i&gt;%1&lt;/i&gt; 未能在 %2 秒内完成。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>无法启动命令 &lt;i&gt;%1&lt;/i&gt;。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>命令 &lt;i&gt;%1&lt;/i&gt; 以退出代码 %2 完成。</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>外部命令已崩溃。</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>外部命令未成功完成。</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>无法启动外部命令。</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>外部命令已完成，但出现了错误。</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>启动命令时出现内部错误。</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>此磁盘</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>安装程序调整磁盘“%2”上的分区 %1 大小失败。</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>安装程序未能成功设置分区 %1 的标记。</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>查看操作方法</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>此电脑上尚未更改任何内容。</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>尚未更改任何内容。</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>正在检查</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>重新检查</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>返回</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>安装</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>继续</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>立即重启</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>关闭安装程序</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>不更改这些设置，你仍然可以替换 Windows。</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>接受 Microsoft 的条款，即可在安装后立即设置 Windows。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>以后可在“设置”的“Windows 应用”中找到。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>以后可在“设置”的“游戏”中找到。</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>以后可在 Store 中找到这些应用。</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>在最后一步之前，磁盘上不会有任何更改。</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>重启后再创建账户。</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>你可以让它继续运行，稍后再回来。</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>请保存或抄写密钥，然后才能继续。</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>从头开始</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>请制作新的 U 盘以继续。</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>安装位置</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>安装</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>安装 Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>选择帮助</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>获取帮助</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>调试信息</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>关闭安装程序</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>你的设置</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程序</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>游戏</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>应用</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>问题</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>语言和键盘</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>条款</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>这台电脑</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁盘密码</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows 正在使用 BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows 快速启动已开启</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>安全启动已开启</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>正在使用电池</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>安装前请接通电源。如果中途电池耗尽，Wild OS 将无法启动。</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>已接通电源</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows 没有完全关机</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>空间充足</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows (C:) 上有 %1 GB 可用空间。Wild OS 需要 40 GB。</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>安全启动已关闭</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>无论开启还是关闭，Wild OS 都能运行。无需更改。</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS 也可以用这种方式安装。无需更改任何内容。</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) 即将装满</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows 有 %1 GB 可用空间。Wild OS 需要其中的 40 GB 才能与 Windows 并存。</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>你的 %1 GB 磁盘空间充足。Wild OS 需要 40 GB。</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>空间不足</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS 需要至少 40 GB 的磁盘。这里最大的磁盘为 %1 GB。</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows 自带的驱动器加密。请在 Windows 中暂停它，这样才能缩小其驱动器。</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>它让 Windows 处于半睡眠状态，从其他系统打开文件时可能会损坏文件。</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS 可与它配合使用，请保持开启。</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>安装完成之前，请保持接通电源。</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>其驱动器仍被标记为使用中，因此还不能缩小。请先正常关闭 Windows。</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>这台电脑以传统 BIOS 模式启动</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>此 U 盘已损坏</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>其中一些文件无法读取，安装会失败。请重新下载 Wild OS 并制作新的 U 盘。</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>保护你的文件</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁盘密码</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>太短</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>弱</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>一般</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>良好</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>强</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>再次输入</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>密码一致</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>密码尚不一致</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>创建恢复密钥</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS 会用密码锁定它在磁盘上使用的部分，每次启动电脑时都需要输入该密码。</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>加密此磁盘</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>推荐。没有密码，任何人都无法读取其中的内容。</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>任何拿到这台电脑或取出其磁盘的人，都可以读取你的文件。</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>请至少使用 8 个字符。</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>忘记密码时的备用解锁方式。你会在最后保存或抄写它。</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>如果密码和恢复密钥都丢失，任何人都无法找回你的文件，我们也不能。</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>如果丢失密码，任何人都无法找回你的文件，我们也不能。</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>以后若要开启加密，必须重新安装。</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS 已安装</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>你的恢复密钥</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>保存到 U 盘</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>我已记下</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>重新查找</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>无法添加恢复密钥，因此只有磁盘密码能解锁磁盘。</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>安装未完成</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>重启前还有一件事。请将此密钥保存在这台电脑以外的地方。</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>现在重启。接下来创建账户并连接 Wi-Fi。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>拔出 U 盘，然后重启。接下来创建账户、连接 Wi-Fi，并把文件带过来。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>拔出 U 盘，然后重启。接下来创建账户并连接 Wi-Fi。</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>如果忘记密码，可用它解锁磁盘。它只会在此时显示这一次。</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1，已插入</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>保存到这里</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>未找到 U 盘</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>请插入一个 U 盘（不能是 Wild OS 所在的那个），然后按“重新查找”。</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>你已抄写恢复密钥。</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>恢复密钥已保存到 U 盘。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>电脑启动时，会有菜单让你选择 Wild OS 或 Windows。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>电脑启动时，会有菜单让你选择 Wild OS 或另一个系统。</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>安装在准备磁盘时停止。启动菜单中未添加任何内容。</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>安装在用密码锁定磁盘时停止。启动菜单中未添加任何内容。</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>安装在复制系统文件时停止。启动菜单中未添加任何内容。</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>安装在应用你的选择时停止。启动菜单中未添加任何内容。</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>安装在设置启动菜单时停止。</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>出了什么问题</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>可以尝试的方法</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>换一个 USB 端口，或在另一台电脑上重新制作 U 盘，然后从头开始。</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>从头开始。如果仍在同一处停止，请到 wildos.io 寻求帮助并发送日志。</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>完整详细信息</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>已在此会话的主文件夹中保存为 installation.log。</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>日志逐步记录了安装程序所做的操作。</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>打开日志</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>未接受许可证</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>只有勾选第一页上的复选框后，才会安装 Wild OS。此电脑上没有更改任何内容。</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>无法添加恢复密钥</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>在添加密钥之前，安装程序丢失了磁盘密码或恢复密钥。</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>安装程序没有找到可添加密钥的加密分区。</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup 无法将密钥添加到 {}：{}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>安装 Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>系统安装程序</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>将 Wild OS 安装到此电脑</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>安装;安装程序;calamares;设置;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>搜索布局</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>没有与“%1”匹配的布局</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>选择语言和键盘</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>从现在起以及安装完成后，Wild OS 都会使用这些设置。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>语言</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>搜索语言</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>没有与“%1”匹配的语言</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>键盘</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>试试按键</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>输入几个字母和符号，例如 %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>磁盘密码将用此键盘输入，请检查密码中要用到的符号。</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>自由软件，不提供担保</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>可自由使用、复制、修改和分享</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>按原样提供，不附带任何担保</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>没有人保证 Wild OS 能在此电脑上运行、适合特定用途或没有缺陷。</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>制作者不承担责任</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>继续之前请先备份</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>安装会更改你的磁盘。请先将不能丢失的内容复制到安全的地方。</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>阅读完整许可证</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS 免费且开源。安装之前，请先了解这意味着什么。</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>依据 GNU General Public License 第 3 版或更高版本发布。无需付费，也无需账户。</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>如果文件或工作内容丢失，或者电脑无法启动，在法律允许的范围内，本项目及其贡献者概不负责。</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>我接受 Wild OS 不提供任何担保，并自行承担安装风险。</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>其他软件适用各自的条款，包括 Brave、硬件驱动程序以及你从 Store 添加的任何内容。Windows 程序需要你自己的 Windows 许可证，并须遵守 Microsoft 的条款。</translation>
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
            <translation>邮件和日历</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>便笺</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>你的设置</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程序</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>游戏</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>应用</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>一份真正的 Windows 在后台运行，你看不到它。其中的程序会像其他应用一样出现在“开始”菜单中。</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>选择你的游戏来自哪里。Wild OS 会安装相应的应用，并开启它们需要的功能。</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>要运行 Windows 程序吗？</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>这台电脑有 %1 GB 内存，而此功能需要 8 GB，因此无法在这里开启。</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>要玩游戏吗？</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>为这台电脑设置好 Steam。大多数 Windows 游戏无需 Windows 就能在这里运行。</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>让我选择</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>你想用哪个浏览器？</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wild OS 该如何运行？</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>完整体验</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>玻璃效果、动画和小组件，并针对速度做了优化。最适合内存为 8 GB 或以上的电脑。</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>节省内存</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>减少后台运行的内容，并压缩闲置的内存。最适合较旧的电脑。</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>这台电脑可以吗？</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>内存</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>这台电脑有 %1 GB。需要 8 GB。</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>虚拟化</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>已开启。</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>已在这台电脑的固件中关闭。必须先开启它，只需一分钟。</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows 许可证</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>这台电脑出厂自带 Windows 11 Pro，因此会使用它自己的许可证。无需购买任何东西。</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>这台电脑出厂自带 Windows Home。设置过程中会要求你输入 Windows 11 Pro 密钥。</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>这台电脑出厂自带 Windows 许可证，因此会使用它。如果它是 Windows Home 的许可证，设置过程中会要求你输入 Windows 11 Pro 密钥。</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>你的选择</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windows 可使用的内存</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>仅在 Windows 程序打开时占用</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>何时设置</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>在后台进行，约需 35 分钟。期间你可以使用电脑</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>安装后立即设置</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>以后由我来启动</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>我接受 Microsoft 针对 %1 的许可条款</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>最大的游戏商店。其中的大多数 Windows 游戏在这里可以直接运行。</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games 和 GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>通过 Heroic 应用，在一个地方使用两者。</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>以新方式启动</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>以旧方式启动</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>此安装程序是以 UEFI 模式启动的。</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>安全启动</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>已关闭。安装后，Wild OS 会一步步引导你开启它。</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>安全芯片</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>这台电脑有 TPM 2.0 芯片。</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>这些游戏需要 TPM 2.0 芯片，而这台电脑没有。</translation>
        </message>
        <message>
            <source>No</source>
            <translation>否</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>是</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>文档</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>电子表格</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>演示文稿</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>电子邮件、日程、联系人和任务</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>快速笔记和清单</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>共五个问题。任何回答以后都可以在“设置”中更改。</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>关闭你不需要的内容。它们都会保留在 Store 中。</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>例如 Microsoft Office，通过在后台运行的真正的 Windows 来使用。需要 45 GB 磁盘空间和 Windows 11 Pro 许可证。</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>需要 Wild OS 办公应用吗？</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write、Tables、Slides、邮件和日历，以及便笺。无论如何选择，都会包含音乐、视频、PDF 和 Capture。</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>全部</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>无</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave 已内置，可拦截广告和跟踪器。</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 会在你首次登录时安装，并成为默认浏览器。</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>在这台电脑上未找到。设置过程中会要求你输入 Windows 11 Pro 密钥。</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>阅读 Microsoft 的条款</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>带反作弊的网络游戏</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>有些游戏只能在可证明未被篡改的电脑上启动。此选项会让电脑为它们做好准备。</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>这台电脑支持反作弊吗？</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>反作弊在传统模式下永远无法运行。请先以 UEFI 模式重新启动安装程序。</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steam 和许多游戏需要的 32 位支持会自动为你开启。</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>准备磁盘</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>正在准备磁盘</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>加密</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>正在用你的密码锁定磁盘</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>系统文件</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>正在复制系统文件</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>设置</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>启动菜单</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>正在设置启动菜单</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>仍在进行此步骤。有些电脑在这里需要几分钟。</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>仍在进行此步骤，已用 %n 分钟。有些电脑在这里需要几分钟。</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>正在安装 Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>这大约需要 10 分钟。你可以让它继续运行，稍后再回来。</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>收尾</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>正在计算剩余时间</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>大约还剩 1 分钟</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>大约还剩 %n 分钟</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>安装进度</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>关</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>完成</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>正在进行</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>最后</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>接下来</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>正在应用你的语言、键盘和选择</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>一切从这里开始</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>按 Windows 键并输入内容。“开始”会查找这台电脑上的应用、文件和设置，你输入的任何内容都不会离开这台电脑。</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>内置邮件和日历</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>只需添加一次电子邮件账户，邮件、日程和联系人就会集中在一起。</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>打开你已有的文件</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables、Write 和 Slides 可以打开和保存 Excel、Word 和 PowerPoint 文件。</translation>
        </message>
    </context>
    <context>
        <name>summaryq</name>
        <message>
            <source>%1, %2</source>
            <extracomment>The name of a disk and its size.</extracomment>
            <translation>%1（%2）</translation>
        </message>
        <message>
            <source>Ready to install</source>
            <translation>已准备好安装</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1，未加密</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>位置</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>另一个系统</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>将清除</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>无</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>此磁盘上的所有内容</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>更改</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>反作弊</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程序</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 以及 5 个办公应用中的 %2 个</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>附带应用</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>登录之后</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1，在后台设置</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>没有其他需要设置的内容</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>这是磁盘发生任何更改之前的最后一步。</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1，不含办公应用</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 和所有办公应用</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1，节省内存</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1，完整体验</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>与 Windows 并存，Windows 将缩小到 %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>与另一个系统并存，该系统将缩小到 %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>取代 %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>取代 Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>整个磁盘</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>你设置的分区</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1，已加密</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>包括 Windows 及其所有文件和程序。</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>包括另一个系统及其所有文件。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>语言</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1，%2 键盘</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>大约需要 10 分钟。请让电脑保持接通电源。</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>正在检查此电脑。</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>无法在此电脑上安装 Wild OS</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>这台电脑</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>需要先在 Windows 中更改一项设置，Wild OS 才能与它并存。如果替换 Windows，则无需更改。</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>需要先在 Windows 中更改两项设置，Wild OS 才能与它并存。如果替换 Windows，则两项都无需更改。</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>需要先在 Windows 中更改三项设置，Wild OS 才能与它并存。如果替换 Windows，则三项都无需更改。</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>有一项需要你注意。</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>一切就绪，可以安装 Wild OS。</translation>
        </message>
    </context>
</TS>
