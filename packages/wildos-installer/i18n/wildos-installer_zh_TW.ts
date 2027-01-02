<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_TW">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>要關閉安裝程式嗎？</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>您在這裡選擇的內容都不會保留，磁碟會維持原狀。</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>錯誤</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>安裝失敗</translation>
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
            <translation>這個磁碟上已安裝 %1。再次安裝會取代它，以及磁碟上的所有其他內容。</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>開機載入程式的安裝位置：</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>開機分割區：</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>無 swap 分割區</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>以 %2 取代 %1</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>取代一個分割區</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>磁碟(&amp;D)</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>交換檔案</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>此儲存裝置上已有作業系統，但分割表 &lt;strong&gt;%1&lt;/strong&gt; 與需要的 &lt;strong&gt;%2&lt;/strong&gt; 不同。&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;即時工作階段正在使用這個磁碟的一部分，因此 Wild OS 無法變更它。請選擇其他磁碟。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;這個磁碟屬於未在運作的 RAID 組，因此 Wild OS 無法變更它。請選擇其他磁碟。&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>我們在這部電腦上找到 %1，但無法在它旁邊為 %2 騰出空間。可能是可用空間不足，或已被 BitLocker 鎖定。</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>我們在這部電腦上找到其他系統，但無法在它們旁邊為 %1 騰出空間。</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>要將 %1 安裝在哪裡？</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>另一個系統</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 和 Windows 程式需要 %2。請分配更多空間給 %1，或在「您的設定」中關閉 Windows 程式。</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 及其中的所有檔案都會被清除。</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 及其中 %2 的檔案都會被清除。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 本身和 Windows 程式使用 %2，您的檔案使用 %3。</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 本身使用 %2，您的檔案使用 %3。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 使用整個磁碟。%2 及其中的所有檔案都會被清除。</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 使用整個磁碟。其他系統及其中的所有檔案都會被清除。</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 保留 %2，目前已使用 %3。</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 需要 %2。請分配更多空間給它。</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>選擇分割區以及每個分割區的用途。適合有經驗的使用者。</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>請先複製要保留的內容。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>磁碟上的所有內容都會被清除，包括已有的 %1 和您的檔案。</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>磁碟上的所有內容都會被清除。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>這個磁碟上的所有內容都會被清除，包括 %1 及其中的所有檔案和程式。請先複製要保留的內容。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>這個磁碟上的所有內容都會被清除，包括 %1 及其中 %2 的檔案和程式。請先複製要保留的內容。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>這個磁碟上的所有內容都會被清除。</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>這個磁碟上的所有內容都會被清除。請先複製要保留的內容。</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>各占一半</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>要分配多少空間給 %1？</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>正在使用中。請在「檔案」中將它退出，然後重新啟動安裝程式。</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>它是某個更大的磁碟區的一部分。</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>保留 %1 並加入 %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>保留其他系統並加入 %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Windows 有 40 GB 可用空間後才能使用。請查看「這部電腦」。</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>變更「這部電腦」中列出的 Windows 設定後才能使用。</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>這個磁碟上的其他內容不會被清除。</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>不會清除任何內容。</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>建議，%1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行設定磁碟</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>最小，%1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>這個磁碟上的系統從它啟動。</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>以下分割區無法取代</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>這部電腦有一個 %1 的磁碟，上面有 %2。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>這部電腦有一個 %1 的磁碟，上面沒有其他系統。</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>這部電腦有一個 %1 的磁碟，上面有其他系統。</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>這是一個 %1 的磁碟，上面有 %2。</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>這是一個 %1 的磁碟，上面沒有其他系統。</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>這是一個 %1 的磁碟，上面有其他系統。</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>這種較舊的磁碟 (MBR) 沒有位置容納 %1 需要的額外分割區。</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>太小。%1 需要 %2。</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>使用整個磁碟</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>%1 要取代哪個分割區？</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>由您選擇分割區。該分割區會被清除，由 %1 取代，其他分割區保持不變。</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>每次啟動電腦時，您可以選擇要使用哪一個。不會清除任何內容。</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>此電腦未滿足安裝 %1 的最低配備。&lt;br/&gt;安裝無法繼續。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>安裝程式在磁碟 '%1' 上建立分割區失敗。</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>安裝程式在 %1 上建立分割區表格失敗。</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>安裝程式刪除分割區 %1 失敗。</translation>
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
            <translation>&lt;b&gt;沒有空間可建立開機分割區。&lt;/b&gt; 這個磁碟已有四個主要分割區。請刪除一個，或使用延伸分割區內的分割區。</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;將清除：%1。&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>新增分割區</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS 開機區域</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>選擇用途</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>刪除</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>不使用</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI 開機檔案</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI 系統</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>加密</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>清除並格式化</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>在這部 BIOS 電腦上，會隨 Wild OS 系統分割區一起建立。開機程式會將自身的一部分存放在這裡。</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>會隨 Wild OS 系統分割區一起建立。它存放輸入磁碟密碼之前電腦所需的內容，因此永遠不會加密。</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>新分割區所需</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>新分割區</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>其他分割區 (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行設定磁碟</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>與 Windows 共用</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>大小</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>交換空間</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>復原所有變更</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>使用與系統相同的密碼</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS 開機檔案</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS 系統</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>將建立 %n 個新分割區。</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows 和 Wild OS 都從這裡啟動。Wild OS 只會加入自己的開機項目，不會變更其他任何內容。</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows 及其檔案會維持原狀。</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows 資料</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows 修復</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows 保留</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows 開機檔案</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>清除其中的內容並重新開始</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>您的檔案（主資料夾）</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>用於在 BIOS 電腦上從 GPT 開機</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>掛載於 %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>沒有 Wild OS 能辨識的檔案系統</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>尚未格式化</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>記憶體用滿時使用</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>記憶體用滿時使用，已加密</translation>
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
            <translation>選擇磁碟每個部分的用途。</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>選擇新分割區的用途。</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>可用空間</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>維持原狀</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>新分割區</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>為 Wild OS 系統選擇磁碟的一個部分。</translation>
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
            <translation>Wild OS 希望系統有 %1。現在這樣也能使用，但空間可能會用完。</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>不會清除任何內容，將建立 %n 個新分割區。</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>不會清除任何內容。</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows 及其檔案。若要在它旁邊騰出空間，請返回並選擇「保留 Windows 並加入 Wild OS」；若要清除它，請在這裡將其刪除。</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>安裝程式格式化在磁碟 '%2' 上的分割區 %1 失敗。</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>安裝程式並未以管理員權限執行。</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>系統沒有足夠的記憶體。至少需要 %1 GiB。</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>沒有足夠的磁碟空間。至少需要 %1 GiB。</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>安裝說明</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>安裝大約需要 10 分鐘。在最後一個步驟按下「安裝」之前，磁碟上的任何內容都不會變更，因此您可以先四處看看。</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>語言和鍵盤</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>選擇與按鍵印字相符的配置，並在輸入方塊中試打。這會影響磁碟密碼，而您必須在載入其他任何內容之前輸入該密碼。</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>這部電腦</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>檢查這部電腦。琥珀色標記表示需要先在 Windows 中變更的設定，之後 Wild OS 才能與它並存。如果要取代 Windows，則都不需要變更。</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>您的設定</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>幾個關於您會如何使用這部電腦的問題。略過的項目之後可以在「設定」中設定。</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>安裝位置</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>保留 Windows 並共用磁碟、取代 Windows，或自行設定分割區。</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁碟密碼</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>電腦關機時鎖定所有內容。復原金鑰是備用的解鎖方式，以防您忘記密碼。</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>安裝之後</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>電腦重新啟動後，Wild OS 會詢問您的地區、Wi-Fi 和帳戶，也可以從 Windows 帶來您的檔案。</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>哪一種方式適合我？</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>保留 Windows 並加入 Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>如果您偶爾仍需要 Windows，這是最佳選擇。兩者都會保留在磁碟上，每次開機時由您選擇要啟動哪一個。Windows 會保留其檔案，分配給 Wild OS 的空間來自 Windows 的可用空間。</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>以 Wild OS 取代 Windows</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>如果您不再使用 Windows，這是最佳選擇。磁碟上的所有內容都會被清除，因此請先將檔案複製到 USB 磁碟機或線上儲存空間。Wild OS 會使用整個磁碟。</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>取代一個分割區</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>如果您已經為 Wild OS 建立了分割區，或想用它取代另一個系統，這是最佳選擇。您選擇一個分割區，只有該分割區會被清除。Wild OS 需要的一切都放在其中。</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>自行設定磁碟</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>適合了解分割區的使用者。由您決定磁碟每個部分的用途、大小以及是否加密。</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>開啟虛擬化</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows 程式會在一套 Windows 中執行，這需要處理器的虛擬化功能。它是電腦韌體（也就是其他任何東西啟動之前出現的選單）中的一項設定。開啟它不會變更其他任何內容。</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>它的名稱</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x、Intel Virtualization Technology、AMD-V 或 SVM Mode。通常位於 Advanced、CPU Configuration 或 Security 底下。</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>重新啟動電腦。開機時，請按畫面上顯示的 Setup 或 BIOS 按鍵，通常是 F2、Delete、F10 或 Esc。</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>找到虛擬化設定，並設為 Enabled（啟用）。</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>儲存並離開（通常按 F10），然後再次啟動這個安裝程式。</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>以 UEFI 模式啟動安裝程式</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>這個安裝程式是以舊方式（傳統 BIOS 模式）啟動的。Wild OS 這樣也能正常安裝，但有反作弊的遊戲需要電腦以新方式（UEFI）開機，並開啟 Secure Boot。</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>插著 USB 隨身碟重新啟動電腦。開機時，請按開機選單的按鍵，通常是 F12、F11、F8 或 Esc。</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>選擇 USB 隨身碟中以 UEFI 開頭的項目。</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>如果沒有 UEFI 項目，請開啟韌體設定（通常按 F2 或 Delete），關閉 CSM 或 Legacy 支援，儲存後再試一次。</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>在 Windows 中暫停 BitLocker</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker 是 Windows 內建的磁碟機加密功能。它開啟時，Windows 以外的任何程式都無法安全地縮小 Windows 磁碟機，而 Wild OS 正是透過縮小它來騰出空間。暫停狀態會持續到 Windows 下次重新啟動，之後 Windows 會自動將它重新開啟。</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>開始之前</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>請確認您知道 Microsoft 帳戶的密碼，或持有 BitLocker 修復金鑰。Windows 可能會要求輸入。</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>重新啟動電腦並啟動 Windows。</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>開啟「設定」，然後依序選擇「隱私權與安全性」、「裝置加密」。在某些版本上，請改為在「開始」功能表搜尋「管理 BitLocker」。</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>選擇「暫停保護」（或關閉「裝置加密」）並確認。</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>從 Windows 直接重新啟動回到這個安裝程式，然後按「重新檢查」。</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>在 Windows 中關閉快速啟動</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>快速啟動是一項 Windows 設定。關機時，Windows 並沒有真正關閉，而是將自身狀態儲存到磁碟，並讓 Windows 磁碟機維持使用中的狀態。此時從其他系統變更該磁碟機，可能會遺失或損毀檔案。關閉快速啟動後，Windows 的啟動會慢幾秒，但會正常關機。</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>啟動 Windows 並開啟「控制台」，然後依序選擇「硬體和音效」、「電源選項」。</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>選擇左側的「選擇按下電源按鈕時的行為」。</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>選擇「變更目前無法使用的設定」。</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>取消勾選「開啟快速啟動」，然後按「儲存變更」。</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>將 Windows 關機，再次啟動這個安裝程式，然後按「重新檢查」。</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>將 Windows 完全關機</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows 上次沒有完成關機，因此其磁碟機仍標示為使用中。正常關機即可清除該標示。</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>啟動 Windows 並登入。</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>按住 Shift 鍵，同時在「開始」功能表選擇「關機」。</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>再次啟動這個安裝程式，然後按「重新檢查」。</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>在 Windows 中騰出空間</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS 需要 40 GB，取自 Windows 磁碟機上的可用空間。Windows 已使用的空間會保留。</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>啟動 Windows 並開啟「設定」，然後依序選擇「系統」、「儲存空間」。</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>使用「清理建議」，清空資源回收筒，並將影片等大型檔案移到其他磁碟機。</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>可用空間達到 45 GB 以上時，再次啟動這個安裝程式，然後按「重新檢查」。</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>關於磁碟密碼</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS 會加密它在磁碟上使用的部分。沒有磁碟密碼或復原金鑰，其中的內容就無法讀取，即使有人把磁碟拆下來也一樣。</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>復原金鑰</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>解鎖磁碟的另一種方式。請在安裝結束時將它儲存到 USB 隨身碟或抄寫下來，並與這部電腦分開存放。</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>不加密</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>啟動會稍快一些，但任何拿到您電腦的人都能讀取您的檔案。</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>安裝程式記錄檔</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>關閉</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB 磁碟機</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>無法開啟該磁碟機。請嘗試其他磁碟機。</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS 復原金鑰</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>如果忘記安裝 Wild OS 的電腦的磁碟密碼，可以用這個金鑰解鎖其磁碟。請將它存放在該電腦以外的地方。</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>無法將金鑰寫入該磁碟機。請嘗試其他磁碟機。</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>儲存授權條款副本</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>文字檔 (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>無法讀取授權條款檔案。</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>無法將授權條款儲存到該位置。請嘗試其他資料夾或磁碟機。</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU 通用公眾授權條款</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU 通用公眾授權條款，第 3 版</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>第 3 版，2007 年 6 月 29 日</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>完整且未經修改的全文。僅提供英文版。</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>這個系統缺少授權條款檔案。GNU 通用公眾授權條款位於 gnu.org/licenses/gpl-3.0。</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>第 15 條和第 16 條說明擔保與責任。副本會隨 Wild OS 一起安裝。</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>儲存副本</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>關閉</translation>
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
            <translation>為 %1 保留的空間</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>正在蒐集系統資訊……</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>新分割區都無法加密。請返回並關閉加密，或建立新的 Wild OS 系統分割區。</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>沒有可以安裝 Wild OS 的磁碟。</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>沒有用來鎖住磁碟的磁碟密碼。</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
輸出：
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
指令沒有輸出。</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>呼叫程序的參數無效。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>指令 &lt;i&gt;%1&lt;/i&gt; 已當機。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>指令 &lt;i&gt;%1&lt;/i&gt; 未能在 %2 秒內完成。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>指令 &lt;i&gt;%1&lt;/i&gt; 啟動失敗。</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>指令 &lt;i&gt;%1&lt;/i&gt; 結束時有錯誤碼 %2。</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>外部指令當機。</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>外部指令結束失敗。</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>外部指令啟動失敗。</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>外部指令結束時發生錯誤。</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>當啟動指令時發生內部錯誤。</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>這個磁碟</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>安裝程式調整在磁碟 '%2' 上的分割區 %1 的大小失敗。</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>安裝程式未能在分割區 %1 設定旗標。</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>顯示操作方式</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>這部電腦上尚未變更任何內容。</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>尚未變更任何內容。</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>正在檢查</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>重新檢查</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>返回</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>安裝</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>繼續</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>立即重新啟動</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>關閉安裝程式</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>不變更這些設定，您仍然可以取代 Windows。</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>接受 Microsoft 的條款，即可在安裝後立即設定 Windows。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>之後可在「設定」的「Windows 應用程式」中找到。</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>之後可在「設定」的「遊戲」中找到。</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>之後可在 Store 中找到這些應用程式。</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>在最後一步之前，磁碟上不會有任何變更。</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>重新啟動後再建立帳戶。</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>您可以讓它繼續執行，稍後再回來。</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>請儲存或抄下金鑰，才能繼續。</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>重新開始</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>請製作新的 USB 隨身碟以繼續。</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>安裝位置</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>安裝</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>安裝 Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>選擇說明</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>取得協助</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>偵錯資訊</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>關閉安裝程式</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>您的設定</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程式</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>遊戲</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>應用程式</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>問題</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>語言和鍵盤</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>條款</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>這部電腦</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁碟密碼</translation>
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
            <translation>Windows 快速啟動已開啟</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>安全開機已開啟</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>正在使用電池</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>安裝前請接上電源。如果電池中途耗盡，Wild OS 將無法啟動。</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>已接上電源</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows 沒有完全關機</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>空間充足</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows (C:) 上有 %1 GB 可用空間。Wild OS 需要 40 GB。</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>安全開機已關閉</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>不論開啟或關閉，Wild OS 都能運作。不需要變更。</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS 也可以用這種方式安裝。不需要變更任何內容。</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) 即將用滿</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows 有 %1 GB 可用空間。Wild OS 需要其中的 40 GB 才能與 Windows 並存。</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>您的 %1 GB 磁碟空間充足。Wild OS 需要 40 GB。</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>空間不足</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS 需要至少 40 GB 的磁碟。這裡最大的磁碟為 %1 GB。</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows 內建的磁碟機加密。請在 Windows 中暫停它，才能縮小其磁碟機。</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>它會讓 Windows 處於半睡眠狀態，從其他系統開啟檔案時可能會損壞檔案。</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS 可與它搭配使用，請保持開啟。</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>安裝完成之前，請保持接上電源。</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>其磁碟機仍標示為使用中，因此還不能縮小。請先正常關閉 Windows。</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>這部電腦以傳統 BIOS 模式啟動</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>此 USB 隨身碟已損壞</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>其中有些檔案無法讀取，安裝將會失敗。請重新下載 Wild OS 並製作新的隨身碟。</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>保護您的檔案</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>磁碟密碼</translation>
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
            <translation>普通</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>良好</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>強</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>再輸入一次</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>密碼相符</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>密碼尚不相符</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>建立復原金鑰</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS 會用密碼鎖定它在磁碟上使用的部分，每次啟動電腦時都需要輸入該密碼。</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>加密這個磁碟</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>建議使用。沒有密碼，任何人都無法讀取其中的內容。</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>任何拿到這部電腦或取出其磁碟的人，都可以讀取您的檔案。</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>請至少使用 8 個字元。</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>忘記密碼時的備用解鎖方式。您會在最後儲存或抄下它。</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>如果密碼和復原金鑰都遺失，任何人都無法找回您的檔案，我們也不能。</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>如果遺失密碼，任何人都無法找回您的檔案，我們也不能。</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>之後若要開啟加密，必須重新安裝。</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS 已安裝</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>您的復原金鑰</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>儲存到 USB 隨身碟</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>我已抄寫下來</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>重新尋找</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>無法加入復原金鑰，因此只有磁碟密碼能解鎖磁碟。</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>安裝未完成</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>重新啟動前還有一件事。請將這組金鑰存放在這部電腦以外的地方。</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>現在重新啟動。接下來建立帳戶並連線到 Wi-Fi。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>拔出 USB 隨身碟，然後重新啟動。接下來建立帳戶、連線到 Wi-Fi，並把檔案帶過來。</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>拔出 USB 隨身碟，然後重新啟動。接下來建立帳戶並連線到 Wi-Fi。</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>如果忘記密碼，可用它解鎖磁碟。它只會在此時顯示這一次。</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1，已插入</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>儲存到這裡</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>找不到 USB 隨身碟</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>請插入一個 USB 隨身碟（不能是 Wild OS 所在的那個），然後按「重新尋找」。</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>您已抄下復原金鑰。</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>復原金鑰已儲存到 USB 隨身碟。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>電腦啟動時，會有選單讓您選擇 Wild OS 或 Windows。</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>電腦啟動時，會有選單讓您選擇 Wild OS 或另一個系統。</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>安裝在準備磁碟時停止。開機選單中未加入任何項目。</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>安裝在用密碼鎖定磁碟時停止。開機選單中未加入任何項目。</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>安裝在複製系統檔案時停止。開機選單中未加入任何項目。</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>安裝在套用您的選擇時停止。開機選單中未加入任何項目。</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>安裝在設定開機選單時停止。</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>發生了什麼問題</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>可以嘗試的方法</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>換一個 USB 連接埠，或在另一部電腦上重新製作 USB 隨身碟，然後從頭開始。</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>從頭開始。如果仍在同一處停止，請到 wildos.io 尋求協助並傳送記錄檔。</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>完整詳細資料</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>已在此工作階段的主資料夾中儲存為 installation.log。</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>記錄檔逐步記載了安裝程式所做的動作。</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>開啟記錄檔</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>未接受授權條款</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>只有勾選第一頁的核取方塊後，才會安裝 Wild OS。這部電腦上沒有變更任何內容。</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>無法加入復原金鑰</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>在加入金鑰之前，安裝程式遺失了磁碟密碼或復原金鑰。</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>安裝程式找不到可加入金鑰的加密分割區。</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup 無法將金鑰加入 {}：{}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>安裝 Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>系統安裝程式</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>將 Wild OS 安裝到這部電腦</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>安裝;安裝程式;calamares;設定;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>搜尋配置</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>沒有符合「%1」的配置</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>選擇語言和鍵盤</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>從現在起以及安裝完成後，Wild OS 都會使用這些設定。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>語言</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>搜尋語言</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>沒有符合「%1」的語言</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>鍵盤</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>試試按鍵</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>輸入幾個字母和符號，例如 %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>磁碟密碼會用這個鍵盤輸入，請檢查密碼中要用到的符號。</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>自由軟體，不提供擔保</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>可自由使用、複製、修改和分享</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>依現狀提供，不附帶任何擔保</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>沒有人保證 Wild OS 能在這部電腦上運作、適合特定用途或沒有瑕疵。</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>製作者不負賠償責任</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>繼續之前請先備份</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>安裝會變更您的磁碟。請先將不能遺失的內容複製到安全的地方。</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>閱讀完整授權條款</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS 免費且開放原始碼。安裝之前，請先了解這代表什麼。</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>依據 GNU General Public License 第 3 版或更新版本發行。不需付費，也不需要帳戶。</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>如果檔案或工作內容遺失，或電腦無法啟動，在法律允許的範圍內，本專案及其貢獻者概不負責。</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>我接受 Wild OS 不提供任何擔保，並自行承擔安裝風險。</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>其他軟體適用各自的條款，包括 Brave、硬體驅動程式以及您從 Store 加入的任何項目。Windows 程式需要您自己的 Windows 授權，並須遵守 Microsoft 的條款。</translation>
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
            <translation>郵件和行事曆</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>筆記</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>您的設定</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程式</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>遊戲</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>應用程式</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>一套真正的 Windows 會在看不見的地方執行。其中的程式會像其他應用程式一樣出現在「開始」功能表。</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>選擇您的遊戲來源。Wild OS 會安裝對應的應用程式，並開啟它們需要的功能。</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>要執行 Windows 程式嗎？</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>這部電腦有 %1 GB 記憶體，而這項功能需要 8 GB，因此無法在這裡開啟。</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>要玩遊戲嗎？</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>為這部電腦設定好 Steam。大多數 Windows 遊戲不需要 Windows 就能在這裡執行。</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>讓我選擇</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>您想使用哪個瀏覽器？</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wild OS 要如何執行？</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>完整體驗</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>玻璃效果、動畫和小工具，並針對速度調校。最適合記憶體 8 GB 以上的電腦。</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>節省記憶體</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>減少背景執行的項目，並壓縮閒置的記憶體。最適合較舊的電腦。</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>這部電腦可以嗎？</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>記憶體</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>這部電腦有 %1 GB。需要 8 GB。</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>虛擬化</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>已開啟。</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>已在這部電腦的韌體中關閉。必須先開啟它，只要一分鐘。</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows 授權</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>這部電腦出廠時已附 Windows 11 Pro，因此會使用它本身的授權。不需要另外購買。</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>這部電腦出廠時附的是 Windows Home。設定過程中會要求您輸入 Windows 11 Pro 金鑰。</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>這部電腦出廠時已附 Windows 授權，因此會使用該授權。如果是 Windows Home的授權，設定過程中會要求您輸入 Windows 11 Pro 金鑰。</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>您的選擇</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windows 可使用的記憶體</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>只在 Windows 程式開啟時使用</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>設定時間</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>在背景進行，約需 35 分鐘。這段期間您可以使用電腦</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>安裝後立即設定</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>我之後再啟動</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>我接受 Microsoft 對 %1 的授權條款</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>最大的遊戲商店。其中大多數 Windows 遊戲在這裡都能直接執行。</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games 和 GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>透過 Heroic 應用程式，在同一個地方使用兩者。</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>以新方式啟動</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>以舊方式啟動</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>這個安裝程式是以 UEFI 模式啟動的。</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>安全開機</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>已關閉。安裝後，Wild OS 會逐步引導您開啟它。</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>安全性晶片</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>這部電腦有 TPM 2.0 晶片。</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>這些遊戲需要 TPM 2.0 晶片，而這部電腦沒有。</translation>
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
            <translation>文件</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>試算表</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>簡報</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>電子郵件、活動、連絡人和工作</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>快速筆記和清單</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>共五個問題。任何回答之後都可以在「設定」中變更。</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>關閉您不需要的項目。它們都會保留在 Store 中。</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>例如 Microsoft Office，透過在背景執行的真正 Windows 來使用。需要 45 GB 磁碟空間和 Windows 11 Pro 授權。</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>需要 Wild OS 辦公應用程式嗎？</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write、Tables、Slides、郵件和行事曆，以及筆記。無論如何選擇，都會包含音樂、影片、PDF 和 Capture。</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>全部</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>無</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave 已內建，可封鎖廣告和追蹤器。</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 會在您首次登入時安裝，並成為預設瀏覽器。</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>在這部電腦上找不到。設定過程中會要求您輸入 Windows 11 Pro 金鑰。</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>閱讀 Microsoft 的條款</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>使用反作弊的線上遊戲</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>有些遊戲只能在可證明未遭竄改的電腦上啟動。這個選項會讓電腦為它們做好準備。</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>這部電腦支援反作弊嗎？</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>反作弊在傳統模式下永遠無法運作。請先以 UEFI 模式重新啟動安裝程式。</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steam 和許多遊戲需要的 32 位元支援會自動為您開啟。</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>準備磁碟</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>正在準備磁碟</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>加密</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>正在以您的密碼鎖住磁碟</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>系統檔案</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>正在複製系統檔案</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>設定</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>開機選單</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>正在設定開機選單</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>仍在進行這個步驟。有些電腦在這裡需要幾分鐘。</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>仍在進行這個步驟，已用 %n 分鐘。有些電腦在這裡需要幾分鐘。</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>正在安裝 Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>這大約需要 10 分鐘。您可以讓它繼續執行，稍後再回來。</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>收尾</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>正在計算剩餘時間</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>約剩 1 分鐘</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>約剩 %n 分鐘</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>安裝進度</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>關</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>完成</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>進行中</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>最後</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>接下來</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>正在套用您的語言、鍵盤和選擇</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>一切從這裡開始</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>按 Windows 鍵並輸入文字。「開始」會尋找這部電腦上的應用程式、檔案和設定，您輸入的任何內容都不會離開這部電腦。</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>內建郵件和行事曆</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>只要加入一次電子郵件帳戶，郵件、活動和連絡人就會集中在一起。</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>開啟您現有的檔案</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables、Write 和 Slides 可以開啟和儲存 Excel、Word 和 PowerPoint 檔案。</translation>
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
            <translation>已準備好安裝</translation>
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
            <translation>另一個系統</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>將清除</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>無</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>這個磁碟上的所有內容</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>變更</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>反作弊</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 程式</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 以及 5 個辦公應用程式中的 %2 個</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>隨附項目</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>登入之後</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1，在背景設定</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>沒有其他需要設定的項目</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>這是磁碟發生任何變更之前的最後一步。</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1，不含辦公應用程式</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 和所有辦公應用程式</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1，節省記憶體</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1，完整體驗</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>與 Windows 並存，Windows 會縮小到 %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>與另一個系統並存，該系統會縮小到 %1</translation>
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
            <translation>整個磁碟</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>您設定的分割區</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1，已加密</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>包括 Windows 及其所有檔案和程式。</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>包括另一個系統及其所有檔案。</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>語言</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1，%2 鍵盤</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>大約需要 10 分鐘。請讓電腦保持接上電源。</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>正在檢查這部電腦。</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>無法在這部電腦上安裝 Wild OS</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>這部電腦</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>需要先在 Windows 中變更一項設定，Wild OS 才能與它並存。如果要取代 Windows，則不需要變更。</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>需要先在 Windows 中變更兩項設定，Wild OS 才能與它並存。如果要取代 Windows，則兩項都不需要變更。</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>需要先在 Windows 中變更三項設定，Wild OS 才能與它並存。如果要取代 Windows，則三項都不需要變更。</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>有一個項目需要您注意。</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>一切就緒，可以安裝 Wild OS。</translation>
        </message>
    </context>
</TS>
