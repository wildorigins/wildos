<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="sr">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Затворити инсталер?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Ништа што сте овде изабрали неће бити сачувано, а ваш диск остаје какав јесте.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Грешка</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Инсталација није успела</translation>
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
            <translation>%1 је већ инсталиран на овом диску. Поновна инсталација га замењује, као и све остало на диску.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Инсталирај програм за покретање на:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Партиција за покретање:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Без свапа</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Замени %1 системом %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Замени партицију</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Диск</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Свап датотека</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Овај уређај за складиштење већ има оперативни систем, али се табела партиција &lt;strong&gt;%1&lt;/strong&gt; разликује од потребне &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Део овог диска користи пробна сесија, па Wild OS не може да га промени. Изаберите други диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Овај диск припада RAID низу који не ради, па Wild OS не може да га промени. Изаберите други диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>На овом рачунару смо пронашли %1, али %2 не може да направи место поред њега. Можда нема довољно слободног простора или је диск закључан BitLocker-ом.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>На овом рачунару смо пронашли друге системе, али %1 не може да направи место поред њих.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Где треба инсталирати %1?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>други систем</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>За %1 и Windows програме потребно је %2. Дајте систему %1 више места или искључите Windows програме у кораку „Ваше подешавање“.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>Брише се %1 са свим датотекама.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>Брише се %1 са датотекама (%2).</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 добија %2 за себе и Windows програме, а %3 за ваше датотеке.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 добија %2 за себе, а %3 за ваше датотеке.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 добија цео диск. Бришу се %2 и све датотеке тог система.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 добија цео диск. Бришу се други системи и све њихове датотеке.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 задржава %2, а тренутно користи %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>За %1 је потребно %2. Дајте му више места.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Изаберите партиције и чему свака служи. За искусне кориснике.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Прво копирајте све што желите да задржите.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Брише се све на диску, укључујући %1, који је већ на њему, и ваше датотеке.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Брише се све на диску.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Брише се све на овом диску, укључујући %1 и све његове датотеке и програме. Прво копирајте све што желите да задржите.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Брише се све на овом диску, укључујући %1 и %2 датотека и програма на њему. Прво копирајте све што желите да задржите.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Брише се све на овом диску.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Брише се све на овом диску. Прво копирајте све што желите да задржите.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Сваком пола</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Колико места треба да добије %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Тренутно се користи. Избаците је у Датотекама, па поново покрените инсталацију.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Део је већег волумена.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Задржи %1 и додај %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Задржи друге системе и додај %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Није доступно док Windows не буде имао 40 GB слободног простора. Погледајте корак „Овај рачунар“.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Није доступно док се не промене подешавања система Windows наведена у кораку „Овај рачунар“.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Ништа друго на овом диску се не брише.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Ништа се не брише.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Препоручено, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Сами подесите дискове</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Најмање, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Системи на овом диску покрећу се са ње.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Ове не могу да се замене</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Овај рачунар има један диск од %1 и на њему је %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Овај рачунар има један диск од %1 и на њему нема другог система.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Овај рачунар има један диск од %1 и на њему су други системи.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Ово је диск од %1 и на њему је %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Ово је диск од %1 и на њему нема другог система.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Ово је диск од %1 и на њему су други системи.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>На овој старијој врсти диска (MBR) нема места за додатне партиције које су потребне за %1.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Премала. За %1 је потребно %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Користи цео диск</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Коју партицију %1 треба да замени?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Ви бирате партицију. Она се брише, %1 долази на њено место, а остале остају.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>При сваком покретању рачунара бирате који ћете користити. Ништа се не брише.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Овај рачунар не испуњава минималне захтеве за инсталацију %1.&lt;br/&gt;Инсталација не може да се настави.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Инсталер није успео да направи партицију на диску „%1“.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Инсталер није успео да направи табелу партиција на %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Инсталер није успео да избрише партицију %1.</translation>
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
            <translation>%1, шифровано</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Нема места за партицију за покретање.&lt;/b&gt; Овај диск већ има четири примарне партиције. Избришите једну или употребите партицију унутар његове проширене партиције.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Биће обрисано: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Додај партицију</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS област за покретање</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Изаберите чему служи</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Избриши</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Не користи</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI датотеке за покретање</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI систем</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Шифруј</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Обриши садржај и форматирај</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Прави се заједно са системском партицијом Wild OS на овом рачунару са BIOS-ом. Програм за покретање овде чува свој део.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Прави се заједно са системском партицијом Wild OS. Садржи оно што је рачунару потребно пре уноса лозинке диска, па се никада не шифрује.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Потребно за нову партицију</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Нова партиција</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Друга партиција (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Сами подесите дискове</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Дели се са системом Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Величина</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Свап</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Опозови све промене</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Користи исту лозинку као систем</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Датотеке за покретање Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Систем Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Направиће се %n нова партиција.</numerusform>
                <numerusform>Направиће се %n нове партиције.</numerusform>
                <numerusform>Направиће се %n нових партиција.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>И Windows и Wild OS се покрећу одавде. Wild OS додаје сопствену ставку за покретање и не мења ништа друго.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows и његове датотеке остају какви јесу.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Подаци система Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Опоравак система Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Резервисано за Windows</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Датотеке за покретање система Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Брише садржај и почиње испочетка</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Ваше датотеке (лична фасцикла)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>за покретање са GPT-а на рачунарима са BIOS-ом</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>монтирано на %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>нема система датотека који Wild OS познаје</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>још није форматирана</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>користи се када је меморија пуна</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>користи се када је меморија пуна, шифровано</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Заузето: %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Изаберите чему служи сваки део диска.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Изаберите чему служи нова партиција.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Слободан простор</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Остави како јесте</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Ново</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Изаберите један део диска за систем Wild OS.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Величина у GB</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Намена за: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS жели %1 за свој систем. Ово ће радити, али може да се попуни.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Ништа неће бити обрисано, а направиће се %n нова партиција.</numerusform>
                <numerusform>Ништа неће бити обрисано, а направиће се %n нове партиције.</numerusform>
                <numerusform>Ништа неће бити обрисано, а направиће се %n нових партиција.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Ништа неће бити обрисано.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows и његове датотеке. Да бисте направили место поред њега, вратите се и изаберите „Задржи Windows и додај Wild OS“ или овде избришите партицију да бисте га обрисали.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Инсталер није успео да форматира партицију %1 на диску „%2“.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Инсталер није покренут са администраторским правима.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Систем нема довољно радне меморије. Потребно је најмање %1 GiB.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Нема довољно простора на диску. Потребно је најмање %1 GiB.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Помоћ при инсталацији</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Инсталација траје око 10 минута. Ништа се на диску не мења док у последњем кораку не притиснете „Инсталирај“, па можете прво све да разгледате.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Језик и тастатура</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Изаберите распоред одштампан на вашим тастерима и испробајте га у пољу. Важан је за лозинку диска, коју уносите пре него што се било шта друго учита.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Овај рачунар</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Проверава овај рачунар. Жута ознака је подешавање које треба променити у систему Windows да би Wild OS могао да стоји поред њега. За замену система Windows није потребно ниједно од њих.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше подешавање</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Неколико питања о томе како ћете користити овај рачунар. Све што прескочите можете касније подесити у Подешавањима.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Место инсталације</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Задржите Windows и поделите диск, замените га или сами подесите партиције.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Лозинка диска</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Закључава све када је рачунар искључен. Кључ за опоравак је резервни начин приступа, ако заборавите лозинку.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>После инсталације</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Када се рачунар поново покрене, Wild OS пита за регион, Wi-Fi и налог, а може и да пренесе ваше датотеке из система Windows.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Шта је прави избор за мене?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Задржи Windows и додај Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Најбоље ако вам Windows још понекад треба. Оба остају на диску, а при сваком укључивању бирате који се покреће. Windows задржава своје датотеке, а простор који дате систему Wild OS узима се из слободног простора система Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Замени Windows системом Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Најбоље ако вам Windows више не треба. Све на диску се брише, зато прво копирајте своје датотеке на USB диск или у складиште на мрежи. Wild OS добија цео диск.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Замени партицију</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Најбоље ако сте већ направили партицију за Wild OS или га желите уместо другог система. Изаберете једну партицију и само се она брише. Све што је потребно за Wild OS иде у њу.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Сами подесите дискове</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>За оне који познају партиције: одредите чему служи сваки део диска, колико је велик и да ли је шифрован.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Укључивање виртуализације</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows програми раде у копији система Windows којој је потребна виртуализација процесора. То је подешавање у фирмверу рачунара, менију који је доступан пре него што се било шта покрене. Његово укључивање не мења ништа друго.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Како се зове</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V или SVM Mode. Обично је под Advanced, CPU Configuration или Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Поново покрените рачунар. Док се покреће, притисните тастер који приказује за Setup или BIOS: често F2, Delete, F10 или Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Пронађите подешавање виртуализације и поставите га на Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Сачувајте и изађите, обично тастером F10, па поново покрените овај инсталер.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Покретање инсталера у UEFI режиму</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Овај инсталер је покренут на стари начин, у legacy BIOS режиму. Wild OS се и тако инсталира без проблема, али игре са анти-читом траже рачунар покренут на савремен начин, кроз UEFI, са укљученим Secure Boot-ом.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Поново покрените рачунар са уметнутом USB меморијом. Док се покреће, притисните тастер за мени за покретање: често F12, F11, F8 или Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Изаберите ставку USB меморије која почиње са UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Ако нема ставке UEFI, отворите подешавања фирмвера (често F2 или Delete), искључите CSM или подршку за Legacy, сачувајте и покушајте поново.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Паузирање BitLocker-а у систему Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker је сопствено шифровање дискова система Windows. Док је укључен, ништа изван система Windows не може безбедно да смањи Windows диск, а управо тако Wild OS прави себи место. Обустава траје до следећег поновног покретања система Windows, а затим га Windows сам поново укључује.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Пре него што почнете</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Проверите да ли знате лозинку свог Microsoft налога или имате BitLocker кључ за опоравак. Windows може да их затражи.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Поново покрените рачунар и покрените Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Отворите Подешавања, затим „Приватност и безбедност“, па „Шифровање уређаја“. У неким издањима уместо тога у менију Старт потражите „Управљање BitLocker-ом“.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Изаберите „Обустави заштиту“ (или искључите „Шифровање уређаја“) и потврдите.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Из система Windows поново покрените рачунар право у овај инсталер, а затим притисните „Провери поново“.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Искључивање брзог покретања у систему Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Брзо покретање је подешавање система Windows. Када искључите рачунар, Windows се заправо не затвара: чува своје стање на диску и оставља Windows диск у употреби. Промене на том диску из другог система тада могу да изгубе или оштете датотеке. Када је брзо покретање искључено, Windows се покреће неколико секунди спорије и правилно се искључује.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Покрените Windows и отворите Контролну таблу, затим „Хардвер и звук“, па „Опције напајања“.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Са леве стране изаберите „Одаберите шта раде дугмад за напајање“.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Изаберите „Промени подешавања која тренутно нису доступна“.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Опозовите избор „Укључи брзо покретање“ и притисните „Сачувај промене“.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Искључите Windows, поново покрените овај инсталер и притисните „Провери поново“.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Потпуно искључивање система Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows се прошли пут није до краја искључио, па је његов диск означен као да је још у употреби. Правилно искључивање то решава.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Покрените Windows и пријавите се.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Држите тастер Shift док у менију Старт бирате „Искључи“.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Поново покрените овај инсталер и притисните „Провери поново“.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Ослобађање места у систему Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS-у је потребно 40 GB, који се узимају из слободног простора на Windows диску. Windows задржава оно што већ користи.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Покрените Windows и отворите Подешавања, затим „Систем“, па „Складиште“.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Употребите „Препоруке за чишћење“, испразните Корпу за отпатке и преместите велике датотеке, на пример видео снимке, на други диск.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Када буде слободно бар 45 GB, поново покрените овај инсталер и притисните „Провери поново“.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>О лозинки диска</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS шифрује свој део диска. Без лозинке диска или кључа за опоравак његов садржај је нечитљив, чак и некоме ко извади диск.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Кључ за опоравак</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Други начин за откључавање диска. На крају инсталације сачувајте га на USB меморији или га запишите и чувајте даље од овог рачунара.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Без шифровања</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Покреће се мало брже, али свако ко има ваш рачунар може да чита ваше датотеке.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Евиденција инсталера</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Затвори</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB диск</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Тај диск није могао да се отвори. Пробајте други.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Кључ за опоравак система Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Овај кључ откључава диск рачунара на који сте инсталирали Wild OS ако се лозинка диска икада заборави. Чувајте га негде другде, а не уз тај рачунар.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Кључ није могао да се упише на тај диск. Пробајте други.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Сачувај копију лиценце</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Текстуалне датотеке (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Датотека лиценце није могла да се прочита.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Лиценца није могла тамо да се сачува. Пробајте другу фасциклу или диск.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU Општа јавна лиценца</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU Општа јавна лиценца, верзија 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Верзија 3, 29. јун 2007.</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Цео, неизмењен текст. Само на енглеском.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>У овом систему недостаје датотека лиценце. GNU Општа јавна лиценца налази се на gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Одељци 15 и 16 говоре о гаранцији и одговорности. Копија се инсталира са системом Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Сачувај копију</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Затвори</translation>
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
            <translation>Простор који задржава %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Прикупљање података о систему…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Ниједна од нових партиција не може да се шифрује. Вратите се и искључите шифровање или направите нову системску партицију Wild OS.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Нема диска на који Wild OS може да се инсталира.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Нема лозинке диска којом би се диск закључао.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Излаз:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Команда није дала никакав излаз.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Лоши параметри при позиву посла процеса.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; се срушила.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; се није завршила за %2 секунди.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; није могла да се покрене.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; се завршила излазним кодом %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Спољна команда се срушила.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Спољна команда се није завршила.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Спољна команда није могла да се покрене.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Спољна команда се завршила са грешкама.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Унутрашња грешка при покретању команде.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Овај диск</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Инсталер није успео да промени величину партиције %1 на диску „%2“.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Инсталер није успео да постави ознаке на партицији %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Покажи ми како</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>На овом рачунару се још ништа није променило.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Још се ништа није променило.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Провера</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Провери поново</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Назад</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Инсталирај</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Настави</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Поново покрени сада</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Затвори инсталер</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Windows и даље можете да замените, а да ово не мењате.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Прихватите Microsoft-ове услове да бисте подесили Windows одмах после инсталације.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Касније је ово у Подешавањима, под Windows апликације.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Касније је ово у Подешавањима, под Игре.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Касније су оне у апликацији Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>На диску се ништа не мења до последњег корака.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Налог правите после поновног покретања.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Можете да оставите да ради и вратите се.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Сачувајте кључ или га запишите да бисте наставили.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Почни испочетка</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Направите нови USB стик да бисте наставили.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Место инсталације</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Инсталација</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Инсталирајте Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Помоћ при избору</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Потражите помоћ</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Подаци за отклањање грешака</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Затвори инсталер</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше подешавање</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows програми</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Игре</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Апликације</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Питања</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Језик и тастатура</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Услови</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Овај рачунар</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Лозинка диска</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows користи BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Брзо покретање система Windows је укључено</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot је укључен</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Напајање из батерије</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Пре инсталације прикључите рачунар на напајање. Ако се батерија испразни на пола пута, Wild OS се неће покренути.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Прикључено на напајање</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows се није потпуно искључио</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Довољно простора</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>На диску Windows (C:) слободно је %1 GB. Wild OS-у је потребно 40 GB.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot је искључен</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS ради у оба случаја. Не морате то да мењате.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS се инсталира и овако. Ништа не треба мењати.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Диск Windows (C:) је скоро пун</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows има %1 GB слободног простора. Wild OS-у је од тога потребно 40 GB да би био уз Windows.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>На вашем диску од %1 GB има места. Wild OS-у је потребно 40 GB.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Нема довољно простора</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS-у је потребан диск од најмање 40 GB. Највећи овде има %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Сопствено шифровање диска система Windows. Обуставите га у систему Windows да би његов диск могао да се смањи.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Држи Windows у полусну, што може да оштети датотеке отворене из другог система.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS ради са овим, па оставите укључено.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Нека остане прикључен на напајање док се инсталација не заврши.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Диск система Windows је и даље означен као да се користи, па још не може да се смањи. Прво правилно искључите Windows.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Овај рачунар се покреће у застарелом BIOS режиму</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Овај USB стик је оштећен</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Неке датотеке на њему не могу да се прочитају, па инсталација не би успела. Поново преузмите Wild OS и направите нови стик.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Заштитите своје датотеке</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Лозинка диска</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Прекратко</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Слабо</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Осредње</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Добро</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Јако</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Унесите је поново</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Лозинке се поклапају</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Лозинке се још не поклапају</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Направи кључ за опоравак</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS закључава свој део диска лозинком коју уносите при сваком покретању рачунара.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Шифруј овај диск</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Препоручено. Без лозинке нико не може да прочита оно што је на њему.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Свако ко има овај рачунар, или извади његов диск, може да прочита ваше датотеке.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Користите најмање 8 знакова.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Резервни начин приступа ако заборавите лозинку. Кључ ћете сачувати или записати на крају.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Ако изгубите и лозинку и кључ за опоравак, нико не може да врати ваше датотеке, чак ни ми.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Ако изгубите лозинку, нико не може да врати ваше датотеке, чак ни ми.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Шифровање не можете да укључите касније без поновне инсталације.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS је инсталиран</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Ваш кључ за опоравак</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Сачувај на USB меморију</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Имам га записаног</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Потражи поново</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Кључ за опоравак није могао да се дода, па диск откључава само лозинка диска.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Инсталација није довршена</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Још нешто пре поновног покретања. Чувајте овај кључ негде другде, а не на овом рачунару.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Поново покрените сада. Затим правите налог и повезујете се на Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Извадите USB меморију, па поново покрените рачунар. Затим правите налог, повезујете се на Wi-Fi и преносите своје датотеке.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Извадите USB меморију, па поново покрените рачунар. Затим правите налог и повезујете се на Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Он откључава диск ако заборавите лозинку. Приказује се само овај пут.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, прикључено</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Сачувај овде</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB меморија није пронађена</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Прикључите неку другу, а не ону на којој је Wild OS, па притисните „Потражи поново“.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Записали сте свој кључ за опоравак.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Ваш кључ за опоравак је сачуван на USB меморији.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Када се рачунар покрене, у менију бирате Wild OS или Windows.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Када се рачунар покрене, у менију бирате Wild OS или други систем.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Стало је током припреме диска. Ништа није додато у мени за покретање.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Стало је током закључавања диска вашом лозинком. Ништа није додато у мени за покретање.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Стало је током копирања системских датотека. Ништа није додато у мени за покретање.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Стало је током примене ваших избора. Ништа није додато у мени за покретање.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Стало је током подешавања менија за покретање.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Шта је пошло наопако</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Шта да пробате</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Користите други USB порт или поново направите USB меморију на другом рачунару, па почните испочетка.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Почните испочетка. Ако стане на истом месту, потражите помоћ на wildos.io и пошаљите евиденцију.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Сви детаљи</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Сачувано као installation.log у личној фасцикли ове сесије.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>У евиденцији пише шта је инсталер радио, корак по корак.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Отвори евиденцију</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Лиценца није прихваћена</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS се инсталира тек када је поље на првој страници означено. Ништа на овом рачунару није промењено.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Кључ за опоравак није могао да се дода</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Инсталер је изгубио лозинку диска или кључ за опоравак пре него што је могао да дода кључ.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Инсталер није пронашао шифровану партицију којој би га додао.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>Програм cryptsetup није могао да га дода на {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Инсталирај Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Инсталер система</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Инсталирај Wild OS на овај рачунар</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>инсталирај;инсталер;инсталација;calamares;подешавање;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Претражи распореде</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Ниједан распоред не одговара упиту „%1“</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Изаберите језик и тастатуру</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS их користи од сада, као и после инсталације.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Језик</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Претражи језике</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Ниједан језик не одговара упиту „%1“</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Тастатура</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Испробајте тастере</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Унесите неколико слова и симбола, на пример %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Лозинка диска се уноси овом тастатуром, па проверите симболе које у њој користите.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Слободан софтвер, без гаранције</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Можете да га користите, копирате, мењате и делите</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Долази такав какав јесте, без гаранције</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Нико не обећава да ће Wild OS радити на овом рачунару, одговарати одређеном послу или бити без грешака.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Људи који га праве нису одговорни</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Пре наставка направите резервну копију</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Инсталација мења ваш диск. Све што не смете да изгубите прво копирајте на безбедно место.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Прочитај целу лиценцу</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS је бесплатан и отвореног кода. Ево шта то значи пре него што га инсталирате.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Објављен под лиценцом GNU General Public License, верзија 3 или новија. Без накнаде и без налога.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Ако се изгубе датотеке или рад, или рачунар неће да се покрене, пројекат и његови сарадници нису одговорни, у мери у којој закон то дозвољава.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Прихватам да Wild OS долази без гаранције и да га инсталирам на сопствени ризик.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Други софтвер задржава своје услове: Brave, управљачки програми и све што додате из апликације Store. За Windows програме су потребни ваша Windows лиценца и Microsoft-ови услови.</translation>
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
            <translation>Пошта и Календар</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Белешке</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше подешавање</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows програми</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Игре</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Апликације</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Права копија система Windows ради скривено у позадини. Њени програми се појављују у менију Старт као и свака друга апликација.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Изаберите одакле су ваше игре. Wild OS инсталира те продавнице и укључује оно што им је потребно.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Желите ли да користите Windows програме?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Овај рачунар има %1 GB меморије, а потребно је 8 GB, па ово овде не може да се укључи.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Желите ли да играте игре?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Припрема овај рачунар за Steam. Већина Windows игара овде ради без система Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Желим да изаберем</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Који прегледач желите?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Како Wild OS треба да ради?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Потпун доживљај</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Стакло, анимације и виџети, подешени за брзину. Најбоље уз 8 GB меморије или више.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Штедљиво с меморијом</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Мање процеса у позадини и компресовање меморије која се не користи. Најбоље на старијим рачунарима.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Може ли овај рачунар то?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Меморија</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Овај рачунар има %1 GB. Потребно је 8 GB.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Виртуализација</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Укључена.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Искључена у фирмверу овог рачунара. Прво треба да се укључи, а то траје минут.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows лиценца</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Овај рачунар је дошао са системом Windows 11 Pro, па се користи његова лиценца. Не морате ништа да купујете.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Овај рачунар је дошао са системом Windows Home. Током подешавања ћете морати да унесете кључ за Windows 11 Pro.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Овај рачунар је дошао са лиценцом за Windows, па се користи она. Ако је за Windows Home, током подешавања ћете морати да унесете кључ за Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Ваши избори</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Меморија коју Windows сме да користи</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Само док је отворен Windows програм</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Када да се подеси</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Око 35 минута у позадини. За то време можете да користите рачунар</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Одмах после инсталације</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Покренућу то касније</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Прихватам Microsoft-ове услове лиценце за %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Највећа продавница. Већина Windows игара из ње овде ради без икаквих измена.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games и GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Обе на једном месту, кроз апликацију Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Покренуто на савремен начин</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Покренуто на стари начин</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Овај инсталер је покренут у UEFI режиму.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Secure Boot</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Искључено. Wild OS вас после инсталације води кроз укључивање.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Безбедносни чип</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Овај рачунар има чип TPM 2.0.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Овим играма је потребан чип TPM 2.0, а овај рачунар га нема.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Не</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Да</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Документи</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Табеле</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Презентације</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>Е-пошта, догађаји, људи и задаци</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Брзе белешке и листе</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Пет питања. Сваки одговор можете касније променити у Подешавањима.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Искључите све што не желите. Све остаје у апликацији Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>На пример Microsoft Office, уз прави Windows који ради у позадини. Заузима 45 GB на диску и тражи лиценцу за Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Желите ли Wild OS канцеларијске апликације?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Пошта и Календар, и Белешке. Музика, Видео снимци, PDF и Capture стижу у сваком случају.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Све</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Ништа</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave је уграђен и блокира огласе и праћење.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 се инсталира када се први пут пријавите и постаје подразумевани прегледач.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Није пронађена на овом рачунару. Током подешавања биће затражен кључ за Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Прочитајте Microsoft-ове услове</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Игре на мрежи са анти-читом</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Неке се покрећу само на рачунару који може да докаже да није мењан. Ово га припрема за њих.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Може ли овај рачунар да покрене анти-чит?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Анти-чит никада не може да ради у застарелом режиму. Прво поново покрените инсталер у UEFI режиму.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>32-битна подршка, која је потребна за Steam и многе игре, укључује се уместо вас.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Припрема диска</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Припремање диска</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Шифровање</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Закључавање диска вашом лозинком</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Датотеке система</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Копирање датотека система</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Подешавања</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Мени за покретање</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Подешавање менија за покретање</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Овај корак још траје. На неким рачунарима је потребно неколико минута.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Овај корак још траје, досад %n минут. На неким рачунарима је потребно неколико минута.</numerusform>
                <numerusform>Овај корак још траје, досад %n минута. На неким рачунарима је потребно неколико минута.</numerusform>
                <numerusform>Овај корак још траје, досад %n минута. На неким рачунарима је потребно неколико минута.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Инсталирање система Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Ово траје око 10 минута. Можете да оставите рачунар да ради и да се вратите.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Довршавање</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Израчунавање преосталог времена</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Још око минут</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Још око %n минут</numerusform>
                <numerusform>Још око %n минута</numerusform>
                <numerusform>Још око %n минута</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Напредак инсталације</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Искључено</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Готово</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Сада</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>На крају</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Следеће</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Примена језика, тастатуре и ваших избора</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Све почиње овде</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Притисните тастер Windows и куцајте. Старт проналази апликације, датотеке и подешавања на овом рачунару, а ништа што унесете га не напушта.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Уграђени пошта и календар</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Једном додајте налоге е-поште и поруке, догађаји и људи су на једном месту.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Отворите датотеке које имате</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write и Slides отварају и чувају Excel, Word и PowerPoint датотеке.</translation>
        </message>
    </context>
    <context>
        <name>summaryq</name>
        <message>
            <source>%1, %2</source>
            <extracomment>The name of a disk and its size.</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Ready to install</source>
            <translation>Спремно за инсталацију</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, није шифровано</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Где</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Други систем</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Биће обрисано</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Ништа</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Све на овом диску</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Промени</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Анти-чит</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows програми</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 и канцеларијске апликације (%2 од 5)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Садржи</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>После пријаве</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, подешава се у позадини</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Нема више ничега за подешавање</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Ово је последњи корак пре него што се било шта на диску промени.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, без канцеларијских апликација</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 и све канцеларијске апликације</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, штедљиво с меморијом</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, потпун доживљај</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Поред система Windows, који се смањује на %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Поред другог система, који се смањује на %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Уместо: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Уместо система Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Цео диск</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Партиције које сте подесили</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, шифровано</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Укључујући Windows и све његове датотеке и програме.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Укључујући други систем и све његове датотеке.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Језик</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, тастатура %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Траје око 10 минута. Нека рачунар остане прикључен на напајање.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Провера овог рачунара.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS не може да се инсталира на овај рачунар</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Овај рачунар</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Једну ствар у систему Windows треба променити да би Wild OS могао да стоји поред њега. За замену система Windows не треба ништа мењати.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Две ствари у систему Windows треба променити да би Wild OS могао да стоји поред њега. За замену система Windows није потребна ниједна.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Три ствари у систему Windows треба променити да би Wild OS могао да стоји поред њега. За замену система Windows није потребна ниједна.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Једна ствар захтева вашу пажњу.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Све је спремно за Wild OS.</translation>
        </message>
    </context>
</TS>
