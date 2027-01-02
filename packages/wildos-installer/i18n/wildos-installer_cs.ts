<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="cs">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Zavřít instalační program?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Nic z toho, co jste tu vybrali, se neuloží a váš disk zůstane tak, jak je.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Chyba</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Instalace se nezdařila</translation>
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
            <translation>%1 už je na tomto disku nainstalovaný. Nová instalace ho nahradí, stejně jako všechno ostatní na disku.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Nainstalovat zavaděč na:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Spouštěcí oddíl:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Bez odkládacího prostoru</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Nahradit %1 systémem %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Nahradit oddíl</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Disk</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Odkládací soubor</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Na tomto úložném zařízení se už nachází operační systém, ale tabulka rozdělení &lt;strong&gt;%1&lt;/strong&gt; je jiná než potřebná &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Část tohoto disku používá živá relace, takže ho Wild OS nemůže změnit. Vyberte jiný disk.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Tento disk patří do pole RAID, které neběží, takže ho Wild OS nemůže změnit. Vyberte jiný disk.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>V tomto počítači jsme našli %1, ale %2 vedle něj nemůže uvolnit místo. Možná je málo volného místa, nebo je disk zamknutý nástrojem BitLocker.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>V tomto počítači jsme našli další systémy, ale %1 vedle nich nemůže uvolnit místo.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Kam se má %1 nainstalovat?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>jiný systém</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 a programy pro Windows potřebují %2. Dejte systému %1 víc místa, nebo programy pro Windows vypněte v části Vaše nastavení.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>Vymaže se %1 a všechny soubory na něm.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>Vymaže se %1 a %2 souborů na něm.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 dostane %2 pro sebe a programy pro Windows a %3 pro vaše soubory.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 dostane %2 pro sebe a %3 pro vaše soubory.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 dostane celý disk. %2 a všechny soubory v něm se vymažou.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 dostane celý disk. Ostatní systémy a všechny soubory v nich se vymažou.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 si ponechá %2 a dnes využívá %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 potřebuje %2. Dejte mu víc místa.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Vyberte oddíly a k čemu který slouží. Pro zkušené uživatele.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Nejdřív si zkopírujte vše, co si chcete ponechat.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Všechno na disku se vymaže, včetně toho, co už na něm je (%1), a vašich souborů.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Všechno na disku se vymaže.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Všechno na tomto disku se vymaže, i %1 a všechny soubory a programy v něm. Nejdřív si zkopírujte vše, co si chcete ponechat.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Všechno na tomto disku se vymaže, i %1 a soubory a programy v něm (%2). Nejdřív si zkopírujte vše, co si chcete ponechat.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Všechno na tomto disku se vymaže.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Všechno na tomto disku se vymaže. Nejdřív si zkopírujte vše, co si chcete ponechat.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Každému půlka</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Kolik místa má %1 dostat?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Právě se používá. Vysuňte ho v Souborech a spusťte instalátor znovu.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Je součástí většího svazku.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Ponechat %1 a přidat %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Ponechat ostatní systémy a přidat %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Není k dispozici, dokud Windows nemá 40 GB volného místa. Viz Tento počítač.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Není k dispozici, dokud se nezmění nastavení Windows uvedená v části Tento počítač.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Nic dalšího na tomto disku se nevymaže.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Nic se nevymaže.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Doporučeno, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastavit disky ručně</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Nejmenší, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Systémy na tomto disku se z něj spouštějí.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Tyto nahradit nejde</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Tento počítač má jeden disk (%1), na kterém je %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Tento počítač má jeden disk (%1), na kterém není žádný jiný systém.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Tento počítač má jeden disk (%1), na kterém jsou jiné systémy.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Toto je disk (%1), na kterém je %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Toto je disk (%1), na kterém není žádný jiný systém.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Toto je disk (%1), na kterém jsou jiné systémy.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Na tomto starším typu disku (MBR) není místo pro další oddíly, které %1 potřebuje.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Příliš malý. %1 potřebuje %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Použít celý disk</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Který oddíl má %1 nahradit?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Oddíl vyberete vy. Vymaže se, %1 přijde na jeho místo a ostatní zůstanou.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Při každém spuštění počítače si vyberete, který systém použít. Nic se nevymaže.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Tento počítač nesplňuje minimální požadavky pro instalaci %1.&lt;br/&gt;Instalace nemůže pokračovat.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Instalátoru se nepodařilo vytvořit oddíl na datovém úložišti „%1“.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Instalátoru se nepodařilo vytvořit tabulku oddílů na %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Instalátoru se nepodařilo odstranit oddíl %1.</translation>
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
            <translation>%1, šifrovaný</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Není místo pro spouštěcí oddíl.&lt;/b&gt; Tento disk už má čtyři primární oddíly. Jeden odstraňte, nebo použijte oddíl uvnitř jeho rozšířeného oddílu.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Vymaže se: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Přidat oddíl</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>Spouštěcí oblast BIOS</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Vyberte, k čemu má sloužit</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Odstranit</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Nepoužívat</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>Spouštěcí soubory EFI</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>Systém EFI</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Šifrovat</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Vymazat a naformátovat</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Vytvoří se spolu se systémovým oddílem Wild OS na tomto počítači s BIOSem. Spouštěcí program tu má uloženou svou část.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Vytvoří se spolu se systémovým oddílem Wild OS. Obsahuje to, co počítač potřebuje před zadáním hesla disku, takže se nikdy nešifruje.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Potřeba pro nový oddíl</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Nový oddíl</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Jiný oddíl (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastavit disky ručně</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Sdílený s Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Velikost</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Odkládací prostor</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Vrátit všechny změny</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Používá stejné heslo jako systém</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Spouštěcí soubory Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Systém Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Vytvoří se %n nový oddíl.</numerusform>
                <numerusform>Vytvoří se %n nové oddíly.</numerusform>
                <numerusform>Vytvoří se %n nových oddílů.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Odsud se spouští Windows i Wild OS. Wild OS přidá vlastní položku pro spuštění a nic jiného nezmění.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows a jeho soubory zůstanou tak, jak jsou.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Data Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Obnovení Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Vyhrazeno pro Windows</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Spouštěcí soubory Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Smaže obsah a začne načisto</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Vaše soubory (domovská složka)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>pro spouštění z GPT na počítačích s BIOSem</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>připojený v %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>žádný systém souborů, který Wild OS zná</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>zatím nenaformátovaný</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>používá se, když je paměť plná</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>používá se, když je paměť plná, šifrovaný</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Využito %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Vyberte, k čemu každá část disku slouží.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Vyberte, k čemu nový oddíl slouží.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Volné místo</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Ponechat beze změny</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Nový</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Vyberte jednu část disku pro systém Wild OS.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Velikost v GB</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Použít %1 pro</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS chce pro svůj systém %1. Takhle to funguje, ale místo se může zaplnit.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Nic se nevymaže a vytvoří se %n nový oddíl.</numerusform>
                <numerusform>Nic se nevymaže a vytvoří se %n nové oddíly.</numerusform>
                <numerusform>Nic se nevymaže a vytvoří se %n nových oddílů.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Nic se nevymaže.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows a jeho soubory. Pokud vedle něj chcete udělat místo, vraťte se a vyberte „Ponechat Windows a přidat Wild OS“, nebo ho tady odstraňte, aby se vymazal.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Instalátoru se nepodařilo vytvořit souborový systém na oddílu %1 jednotky datového úložiště „%2“.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Instalační program není spuštěn s právy správce systému.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Systém nemá dostatek operační paměti. Je potřeba nejméně %1 GiB.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Nedostatek místa na úložišti. Je potřeba nejméně %1 GiB.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Pomoc s instalací</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Instalace trvá asi 10 minut. Na disku se nic nezmění, dokud v posledním kroku nestisknete „Nainstalovat“, takže se můžete nejdřív porozhlédnout.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Jazyk a klávesnice</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Vyberte rozložení, které je natištěné na klávesách, a vyzkoušejte ho v poli. Záleží na něm u hesla disku, které zadáváte dřív, než se cokoli jiného načte.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tento počítač</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Zkontroluje tento počítač. Oranžová značka je nastavení, které je potřeba změnit ve Windows, než vedle něj může být Wild OS. K nahrazení Windows není potřeba žádné z nich.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavení</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Několik otázek o tom, jak budete tento počítač používat. Cokoli přeskočíte, můžete nastavit později v Nastavení.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Kam instalovat</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Ponechte Windows a rozdělte disk, nahraďte ho, nebo si oddíly nastavte sami.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Heslo disku</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Když je počítač vypnutý, vše zamkne. Klíč pro obnovení je náhradní přístup pro případ, že heslo zapomenete.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Po instalaci</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Po restartu počítače se Wild OS zeptá na oblast, Wi-Fi a účet a může přenést vaše soubory z Windows.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Která možnost je pro mě ta pravá?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Ponechat Windows a přidat Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Nejlepší, pokud Windows ještě občas potřebujete. Oba systémy zůstanou na disku a při každém zapnutí si vyberete, který se spustí. Windows si ponechá své soubory a místo, které dáte systému Wild OS, se vezme z volného místa Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Nahradit Windows systémem Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Nejlepší, pokud už Windows nepotřebujete. Všechno na disku se vymaže, takže si nejdřív zkopírujte soubory na USB disk nebo do online úložiště. Wild OS dostane celý disk.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Nahradit oddíl</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Nejlepší, pokud jste už pro Wild OS oddíl vytvořili nebo ho chcete místo jiného systému. Vyberete jeden oddíl a vymaže se jen ten. Všechno, co Wild OS potřebuje, se vejde do něj.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastavit disky ručně</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Pro ty, kdo se v oddílech vyznají: určete, k čemu každá část disku slouží, jak je velká a jestli je šifrovaná.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Zapnutí virtualizace</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Programy pro Windows běží v kopii Windows, která potřebuje virtualizaci procesoru. Je to nastavení ve firmwaru počítače, tedy v nabídce, která je k dispozici dřív, než se cokoli spustí. Jejím zapnutím se nic jiného nezmění.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Jak se jmenuje</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V nebo SVM Mode. Obvykle je v části Advanced, CPU Configuration nebo Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Restartujte počítač. Při spouštění stiskněte klávesu, kterou počítač ukáže pro Setup nebo BIOS: často F2, Delete, F10 nebo Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Najděte nastavení virtualizace a přepněte ho na Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Uložte změny a odejděte, obvykle klávesou F10, a znovu spusťte tento instalační program.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Spuštění instalačního programu v režimu UEFI</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Tento instalační program byl spuštěn postaru, v režimu legacy BIOS. Wild OS se tak nainstaluje bez problémů, ale hry s anti-cheatem potřebují počítač spuštěný moderním způsobem, přes UEFI, se zapnutým Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Restartujte počítač s připojeným USB diskem. Při spouštění stiskněte klávesu pro spouštěcí nabídku: často F12, F11, F8 nebo Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Vyberte položku USB disku, která začíná na UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Pokud tam žádná položka UEFI není, otevřete nastavení firmwaru (často F2 nebo Delete), vypněte CSM nebo podporu Legacy, uložte změny a zkuste to znovu.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Pozastavení nástroje BitLocker ve Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker je vlastní šifrování jednotek systému Windows. Dokud je zapnutý, nic mimo Windows nemůže bezpečně zmenšit jednotku s Windows, a právě tak Wild OS získává místo. Pozastavení trvá do příštího restartu Windows, potom ho Windows samo znovu zapne.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Než začnete</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Ujistěte se, že znáte heslo ke svému účtu Microsoft nebo máte obnovovací klíč nástroje BitLocker. Windows o ně může požádat.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Restartujte počítač a spusťte Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Otevřete Nastavení, potom „Ochrana osobních údajů a zabezpečení“ a „Šifrování zařízení“. V některých edicích místo toho v nabídce Start vyhledejte „Spravovat BitLocker“.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Zvolte „Pozastavit ochranu“ (nebo vypněte „Šifrování zařízení“) a potvrďte.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Z Windows restartujte rovnou zpátky do tohoto instalačního programu a stiskněte „Zkontrolovat znovu“.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Vypnutí rychlého spuštění ve Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Rychlé spuštění je nastavení Windows. Při vypnutí se Windows ve skutečnosti neukončí: uloží svůj stav na disk a jednotku s Windows nechá označenou jako používanou. Změny této jednotky z jiného systému pak můžou způsobit ztrátu nebo poškození souborů. S vypnutým rychlým spuštěním startuje Windows o pár sekund pomaleji a vypíná se správně.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Spusťte Windows a otevřete Ovládací panely, potom „Hardware a zvuk“ a „Možnosti napájení“.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Vlevo zvolte „Nastavení tlačítek napájení“.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Zvolte „Změnit nastavení, která nejsou aktuálně k dispozici“.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Zrušte zaškrtnutí „Zapnout rychlé spuštění“ a stiskněte „Uložit změny“.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Vypněte Windows, znovu spusťte tento instalační program a stiskněte „Zkontrolovat znovu“.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Úplné vypnutí Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows minule nedokončilo vypínání, takže je jeho jednotka označená jako stále používaná. Správným vypnutím se to vyřeší.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Spusťte Windows a přihlaste se.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Podržte klávesu Shift a v nabídce Start zvolte „Vypnout“.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Znovu spusťte tento instalační program a stiskněte „Zkontrolovat znovu“.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Uvolnění místa ve Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS potřebuje 40 GB, které se vezmou z volného místa na jednotce s Windows. Windows si ponechá to, co už využívá.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Spusťte Windows a otevřete Nastavení, potom „Systém“ a „Úložiště“.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Použijte „Doporučení k vyčištění“, vysypte Koš a přesuňte velké soubory, třeba videa, na jinou jednotku.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Až bude volných aspoň 45 GB, znovu spusťte tento instalační program a stiskněte „Zkontrolovat znovu“.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>O hesle disku</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS šifruje svou část disku. Bez hesla disku nebo klíče pro obnovení je její obsah nečitelný, a to i pro někoho, kdo disk vyjme.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Klíč pro obnovení</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Druhý způsob, jak odemknout disk. Na konci instalace ho uložte na USB disk nebo si ho zapište a uchovávejte ho mimo tento počítač.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Bez šifrování</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Spouští se o něco rychleji, ale každý, kdo má váš počítač, může číst vaše soubory.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Protokol instalace</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Zavřít</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB disk</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Tento disk se nepodařilo otevřít. Zkuste jiný.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Klíč pro obnovení Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Tento klíč odemkne disk počítače, na který jste nainstalovali Wild OS, pokud se někdy zapomene heslo disku. Uchovávejte ho jinde než u tohoto počítače.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Klíč se na tento disk nepodařilo zapsat. Zkuste jiný.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Uložit kopii licence</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Textové soubory (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Soubor s licencí se nepodařilo přečíst.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Licenci se tam nepodařilo uložit. Zkuste jinou složku nebo jednotku.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>Obecná veřejná licence GNU</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>Obecná veřejná licence GNU, verze 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Verze 3, 29. června 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Úplný, nezměněný text. Pouze v angličtině.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>V tomto systému chybí soubor s licencí. Obecnou veřejnou licenci GNU najdete na gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Záruky a odpovědnosti se týkají oddíly 15 a 16. Kopie se nainstaluje s Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Uložit kopii</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Zavřít</translation>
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
            <translation>Místo ponechané pro %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Shromažďují se informace o systému…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Žádný z nových oddílů nejde zašifrovat. Vraťte se a vypněte šifrování, nebo vytvořte nový systémový oddíl Wild OS.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Není tu žádný disk, na který by šel Wild OS nainstalovat.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Chybí heslo disku, kterým by se disk zamkl.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Výstup:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Příkaz neposkytl žádný výstup.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Chybné parametry volání úlohy procesu.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Příkaz &lt;i&gt;%1&lt;/i&gt; byl neočekávaně ukončen.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Příkaz &lt;i&gt;%1&lt;/i&gt; se nepodařilo dokončit do %2 sekund.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Příkaz &lt;i&gt;%1&lt;/i&gt; se nepodařilo spustit.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Příkaz &lt;i&gt;%1&lt;/i&gt; skončil s návratovým kódem %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Vnější příkaz byl neočekávaně ukončen.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Vnější příkaz se nepodařilo dokončit.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Vnější příkaz se nepodařilo spustit.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Vnější příkaz skončil s chybami.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Vnitřní chyba při spouštění příkazu.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Tento disk</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Instalátoru se nepodařilo změnit velikost oddílu %1 na jednotce „%2“.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Instalátoru se nepodařilo nastavit příznak na oddílu %1</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Ukázat, jak na to</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>V tomto počítači se zatím nic nezměnilo.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Zatím se nic nezměnilo.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Kontroluje se</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Zkontrolovat znovu</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Zpět</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Nainstalovat</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Pokračovat</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Restartovat hned</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Zavřít instalační program</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Windows můžete nahradit i bez změny těchto nastavení.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Přijměte podmínky Microsoftu a Windows se nastaví hned po instalaci.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Později to najdete v Nastavení v části Aplikace pro Windows.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Později to najdete v Nastavení v části Hry.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Později je najdete ve Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Až do posledního kroku se na disku nic nezmění.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Účet si vytvoříte po restartu.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Můžete to nechat běžet a vrátit se později.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Chcete-li pokračovat, uložte si klíč nebo si ho opište.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Začít znovu</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Chcete-li pokračovat, vytvořte nový USB disk.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Kam instalovat</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Instalace</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Nainstalovat Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Pomoc s výběrem</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Získat pomoc</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Ladicí informace</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Zavřít instalační program</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavení</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pro Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Hry</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Aplikace</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Otázky</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Jazyk a klávesnice</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Podmínky</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tento počítač</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Heslo disku</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows používá BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Rychlé spuštění Windows je zapnuté</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Zabezpečené spuštění je zapnuté</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Napájení z baterie</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Před instalací připojte počítač k napájení. Pokud se baterie v půlce vybije, Wild OS se nespustí.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Připojeno k napájení</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows se úplně nevypnulo</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Dostatek místa</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Na disku Windows (C:) je volných %1 GB. Wild OS potřebuje 40 GB.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Zabezpečené spuštění je vypnuté</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS funguje v obou případech. Nemusíte to měnit.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS se nainstaluje i takto. Nic není potřeba měnit.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Disk Windows (C:) je skoro plný</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows má %1 GB volného místa. Wild OS z něj potřebuje 40 GB, aby mohl být vedle Windows.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Na vašem disku o velikosti %1 GB je místo. Wild OS potřebuje 40 GB.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Nedostatek místa</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS potřebuje disk o velikosti aspoň 40 GB. Největší tady má %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Vlastní šifrování disků ve Windows. Pozastavte ho ve Windows, aby šel jeho disk zmenšit.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Nechává Windows v polospánku, což může poškodit soubory otevřené z jiného systému.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS s ním funguje, takže ho nechte zapnuté.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Nechte počítač připojený k napájení, dokud instalace neskončí.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Jeho disk je stále označený jako používaný, takže ho zatím nejde zmenšit. Nejdřív Windows řádně vypněte.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tento počítač se spouští v režimu legacy BIOS</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tento USB disk je poškozený</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Některé soubory na něm nelze přečíst, takže by instalace selhala. Stáhněte Wild OS znovu a vytvořte nový disk.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Chraňte své soubory</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Heslo disku</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Příliš krátké</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Slabé</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Průměrné</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Dobré</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Silné</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Zadejte ho znovu</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Hesla se shodují</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Hesla se zatím neshodují</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Vytvořit klíč pro obnovení</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS zamkne svou část disku heslem, které zadáte při každém spuštění počítače.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Zašifrovat tento disk</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Doporučeno. Bez hesla nikdo nepřečte, co na něm je.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Kdokoli, kdo má tento počítač nebo z něj vyjme disk, může číst vaše soubory.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Použijte alespoň 8 znaků.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Náhradní přístup, když zapomenete heslo. Na konci si ho uložíte nebo opíšete.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Když ztratíte heslo i klíč pro obnovení, nikdo vaše soubory nedostane zpět, ani my.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Když ztratíte heslo, nikdo vaše soubory nedostane zpět, ani my.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Šifrování nejde zapnout později bez nové instalace.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS je nainstalovaný</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Váš klíč pro obnovení</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Uložit na USB disk</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Mám ho zapsaný</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Hledat znovu</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Klíč pro obnovení se nepodařilo přidat, takže disk odemkne jen heslo disku.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Instalace se nedokončila</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Ještě jedna věc před restartem. Uložte si tento klíč jinam než do tohoto počítače.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Teď restartujte počítač. Potom si vytvoříte účet a připojíte se k Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Vyjměte USB disk a restartujte počítač. Potom si vytvoříte účet, připojíte se k Wi-Fi a přenesete své soubory.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Vyjměte USB disk a restartujte počítač. Potom si vytvoříte účet a připojíte se k Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Odemkne disk, když zapomenete heslo. Zobrazuje se jen teď a už nikdy znovu.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, připojeno</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Uložit sem</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>Nenašel se žádný USB disk</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Připojte jiný USB disk než ten s Wild OS a stiskněte „Hledat znovu“.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Klíč pro obnovení máte opsaný.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Klíč pro obnovení byl uložen na USB disk.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Při spuštění počítače si v nabídce vyberete Wild OS nebo Windows.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Při spuštění počítače si v nabídce vyberete Wild OS nebo druhý systém.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Instalace se zastavila při přípravě disku. Do spouštěcí nabídky se nic nepřidalo.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Instalace se zastavila při zamykání disku vaším heslem. Do spouštěcí nabídky se nic nepřidalo.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Instalace se zastavila při kopírování systémových souborů. Do spouštěcí nabídky se nic nepřidalo.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Instalace se zastavila při použití vašich voleb. Do spouštěcí nabídky se nic nepřidalo.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Instalace se zastavila při nastavování spouštěcí nabídky.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Co se pokazilo</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Co zkusit</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Použijte jiný port USB nebo připravte USB disk znovu na jiném počítači a začněte znovu.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Začněte znovu. Pokud se instalace zastaví na stejném místě, požádejte o pomoc na wildos.io a pošlete protokol.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Úplné podrobnosti</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Uloženo jako installation.log v domovské složce této relace.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Protokol krok za krokem popisuje, co instalační program udělal.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Otevřít protokol</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Licence nebyla přijata</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS se nainstaluje až po zaškrtnutí políčka na první stránce. V tomto počítači se nic nezměnilo.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Klíč pro obnovení se nepodařilo přidat</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Instalační program ztratil heslo disku nebo klíč pro obnovení dřív, než mohl klíč přidat.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Instalační program nenašel žádný šifrovaný oddíl, ke kterému by ho přidal.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>Program cryptsetup ho nemohl přidat k {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Nainstalovat Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Instalační program systému</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Nainstalovat Wild OS do tohoto počítače</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>instalovat;instalátor;instalace;calamares;nastavení;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Hledat rozložení</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Výrazu „%1“ neodpovídá žádné rozložení</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Vyberte jazyk a klávesnici</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS je používá od této chvíle i po instalaci.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Jazyk</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Hledat jazyky</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Výrazu „%1“ neodpovídá žádný jazyk</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Klávesnice</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Vyzkoušejte klávesy</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Napište pár písmen a symbolů, například %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Heslo disku se zadává na této klávesnici, proto vyzkoušejte symboly, které v něm používáte.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Svobodný software, bez záruky</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Můžete ho používat, kopírovat, měnit a sdílet</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Dodává se tak, jak je, bez záruky</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Nikdo neslibuje, že Wild OS bude na tomto počítači fungovat, hodit se pro konkrétní úkol nebo být bez chyb.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Lidé, kteří ho tvoří, nenesou odpovědnost</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Než budete pokračovat, zálohujte</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Instalace změní váš disk. Všechno, o co nemůžete přijít, nejdřív zkopírujte na bezpečné místo.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Přečíst celou licenci</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS je zdarma a má otevřený zdrojový kód. Než ho nainstalujete, přečtěte si, co to znamená.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Vydáno pod licencí GNU General Public License, verze 3 nebo novější. Bez poplatků a bez účtu.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Pokud dojde ke ztrátě souborů nebo práce nebo se počítač nespustí, projekt a jeho přispěvatelé nenesou odpovědnost v rozsahu, v jakém to zákon dovoluje.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Beru na vědomí, že Wild OS je bez záruky a že ho instaluji na vlastní riziko.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Ostatní software má vlastní podmínky: Brave, ovladače hardwaru a vše, co přidáte ze Store. Programy pro Windows vyžadují vaši vlastní licenci Windows a podmínky Microsoftu.</translation>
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
            <translation>Pošta a Kalendář</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Poznámky</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavení</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pro Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Hry</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Aplikace</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Skutečná kopie Windows běží skrytě na pozadí. Její programy se objeví v nabídce Start jako každá jiná aplikace.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Vyberte, odkud máte své hry. Wild OS tyto obchody nainstaluje a zapne to, co potřebují.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Chcete spouštět programy pro Windows?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Tento počítač má %1 GB paměti a je potřeba 8 GB, takže to tady zapnout nejde.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Chcete hrát hry?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Připraví tento počítač na Steam. Většina her pro Windows tu běží bez Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Chci si vybrat</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Který prohlížeč chcete?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Jak má Wild OS běžet?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Plný zážitek</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Sklo, animace a widgety, vyladěné na rychlost. Nejlepší s 8 GB paměti nebo více.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Úspora paměti</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Méně procesů na pozadí a komprese nevyužívané paměti. Nejlepší pro starší počítače.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Zvládne to tento počítač?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Paměť</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Tento počítač má %1 GB. Je potřeba 8 GB.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualizace</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Zapnutá.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Vypnutá ve firmwaru tohoto počítače. Nejdřív ji musíte zapnout, zabere to minutku.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Licence Windows</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Tento počítač byl dodán s Windows 11 Pro, takže se použije jeho vlastní licence. Nic nemusíte kupovat.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tento počítač byl dodán s Windows Home. Během nastavení budete požádáni o klíč Windows 11 Pro.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tento počítač byl dodán s licencí Windows, takže se použije. Pokud je pro Windows Home, budete během nastavení požádáni o klíč Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Vaše volby</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Paměť, kterou smí Windows použít</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Jen když je otevřený program pro Windows</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Kdy to nastavit</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Asi 35 minut na pozadí. Počítač můžete mezitím používat</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Hned po instalaci</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Spustím to později</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Přijímám licenční podmínky společnosti Microsoft pro %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Největší obchod. Většina jeho her pro Windows tu běží bez jakýchkoli úprav.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games a GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Obojí na jednom místě, v aplikaci Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Spuštěno moderním způsobem</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Spuštěno postaru</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Tento instalační program byl spuštěn v režimu UEFI.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Zabezpečené spuštění</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Vypnuto. Zapnutím vás Wild OS provede po instalaci.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Bezpečnostní čip</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Tento počítač má čip TPM 2.0.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Tyto hry potřebují čip TPM 2.0 a tento počítač ho nemá.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Ne</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Ano</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Dokumenty</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Tabulky</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Prezentace</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>E-maily, události, lidé a úkoly</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Rychlé poznámky a seznamy</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Pět otázek. Každou odpověď můžete později změnit v Nastavení.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Vypněte, co nechcete. Všechno zůstane k dispozici ve Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Například Microsoft Office, pomocí skutečné kopie Windows na pozadí. Zabere 45 GB na disku a vyžaduje licenci Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Chcete kancelářské aplikace Wild OS?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Pošta a Kalendář a Poznámky. Hudba, Videa, PDF a Capture se nainstalují v každém případě.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Vše</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Žádné</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave je součástí systému a blokuje reklamy a sledovací prvky.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 se nainstaluje při prvním přihlášení a stane se výchozím prohlížečem.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>V tomto počítači se žádná nenašla. Při nastavení budete vyzváni k zadání klíče Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Přečíst podmínky Microsoftu</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Online hry s anti-cheatem</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Některé se spustí jen na počítači, který dokáže prokázat, že do něj nikdo nezasahoval. Tato volba ho na ně připraví.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Zvládne tento počítač anti-cheat?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>V režimu legacy nemůže anti-cheat nikdy fungovat. Nejdřív spusťte instalační program znovu v režimu UEFI.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>32bitová podpora, kterou potřebuje Steam a mnoho her, se zapne za vás.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Příprava disku</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Připravuje se disk</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Šifrování</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Disk se zamyká vaším heslem</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Systémové soubory</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Kopírují se systémové soubory</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Nastavení</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Spouštěcí nabídka</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Nastavuje se spouštěcí nabídka</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Na tomto kroku se stále pracuje. Na některých počítačích trvá pár minut.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Na tomto kroku se stále pracuje, zatím %n minutu. Na některých počítačích trvá pár minut.</numerusform>
                <numerusform>Na tomto kroku se stále pracuje, zatím %n minuty. Na některých počítačích trvá pár minut.</numerusform>
                <numerusform>Na tomto kroku se stále pracuje, zatím %n minut. Na některých počítačích trvá pár minut.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Instaluje se Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Trvá to asi 10 minut. Můžete počítač nechat pracovat a vrátit se později.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Dokončuje se</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Počítá se zbývající čas</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Zbývá asi minuta</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Zbývá asi %n minuta</numerusform>
                <numerusform>Zbývají asi %n minuty</numerusform>
                <numerusform>Zbývá asi %n minut</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Průběh instalace</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Vypnuto</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Hotovo</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Teď</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Nakonec</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Další</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Používá se váš jazyk, klávesnice a volby</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Všechno začíná tady</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Stiskněte klávesu Windows a pište. Nabídka Start najde aplikace, soubory a nastavení v tomto počítači a nic z toho, co napíšete, ho neopustí.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Vestavěná pošta a kalendář</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Přidejte své e-mailové účty jednou a zprávy, události a lidi budete mít pohromadě.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Otevřete soubory, které už máte</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write a Slides otevírají a ukládají soubory aplikací Excel, Word a PowerPoint.</translation>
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
            <translation>Připraveno k instalaci</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, nešifrováno</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Kam</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Druhý systém</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Vymaže se</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Nic</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Všechno na tomto disku</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Změnit</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Anti-cheat</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pro Windows</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 a kancelářské aplikace (%2 z 5)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Obsahuje</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Po přihlášení</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, nastaví se na pozadí</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Nic dalšího není potřeba nastavit</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Toto je poslední krok, než se na disku cokoli změní.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, bez kancelářských aplikací</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 a všechny kancelářské aplikace</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, úspora paměti</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, plný zážitek</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Vedle Windows, který se zmenší na %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Vedle druhého systému, který se zmenší na %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Místo: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Místo Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Celý disk</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Oddíly, které jste nastavili</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, šifrovaný</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Včetně Windows a všech jeho souborů a programů.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Včetně druhého systému a všech jeho souborů.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Jazyk</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, klávesnice %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Trvá asi 10 minut. Nechte počítač připojený k napájení.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Kontroluje se tento počítač.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS nejde na tento počítač nainstalovat</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tento počítač</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Než vedle Windows může být Wild OS, je v něm potřeba změnit jednu věc. K nahrazení Windows není potřeba měnit nic.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Než vedle Windows může být Wild OS, je v něm potřeba změnit dvě věci. K nahrazení Windows není potřeba ani jedna.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Než vedle Windows může být Wild OS, je v něm potřeba změnit tři věci. K nahrazení Windows není potřeba žádná z nich.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Jedna věc vyžaduje vaši pozornost.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Všechno je připraveno pro Wild OS.</translation>
        </message>
    </context>
</TS>
