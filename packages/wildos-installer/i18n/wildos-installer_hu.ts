<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="hu">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Bezárja a telepítőt?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Az itt megadott beállítások nem maradnak meg, a lemeze pedig változatlan marad.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Hiba</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>A telepítés meghiúsult</translation>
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
            <translation>A %1 már telepítve van erre a lemezre. Az újbóli telepítés lecseréli, a lemezen lévő minden mással együtt.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>A rendszertöltő telepítése ide:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Indítópartíció:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Nincs cserehely</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%2 telepítése %1 helyére</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Partíció cseréje</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Lemez</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Lapozófájl</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Ez a tárolóeszköz már tartalmaz egy operációs rendszert, de a(z) &lt;strong&gt;%1&lt;/strong&gt; partíciós tábla eltér a következő szükségestől: &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;A lemez egy részét az élő munkamenet használja, ezért a Wild OS nem tudja módosítani. Válasszon másik lemezt.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Ez a lemez egy nem futó RAID-tömbhöz tartozik, ezért a Wild OS nem tudja módosítani. Válasszon másik lemezt.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Ezen a számítógépen már van %1, de a %2 nem tud helyet csinálni mellette. Lehet, hogy kevés a szabad hely, vagy BitLocker zárolja a lemezt.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Ezen a számítógépen más rendszerek is vannak, de a %1 nem tud helyet csinálni mellettük.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Hová kerüljön a %1?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>egy másik rendszer</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>A %1 és a Windows-programok helyigénye: %2. Adjon több helyet a %1 rendszernek, vagy kapcsolja ki a Windows-programokat az Az Ön beállításai lépésben.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 törlődik, minden rajta lévő fájllal együtt.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 törlődik, a rajta lévő %2 fájllal együtt.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>A %1 ennyit kap magának és a Windows-programoknak: %2, az Ön fájljainak pedig ennyi jut: %3.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>A %1 ennyit kap magának: %2, az Ön fájljainak pedig ennyi jut: %3.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>A %1 a teljes lemezt megkapja. Törlődik: %2 és annak minden fájlja.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>A %1 a teljes lemezt megkapja. A többi rendszer és azok minden fájlja törlődik.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1: %2 marad meg neki, és ma %3 van használatban.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>A %1 helyigénye: %2. Adjon neki több helyet.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Partíciók és szerepük kiválasztása. Tapasztalt felhasználóknak.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Előbb másolja át máshová, amit meg szeretne tartani.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>A lemezen minden törlődik, a rajta már meglévő %1 rendszerrel és az Ön fájljaival együtt.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>A lemezen minden törlődik.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Ezen a lemezen minden törlődik, ezzel együtt: %1 és annak minden fájlja és programja. Előbb másolja át máshová, amit meg szeretne tartani.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Ezen a lemezen minden törlődik, ezzel együtt: %1 és annak fájljai és programjai (%2). Előbb másolja át máshová, amit meg szeretne tartani.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Ezen a lemezen minden törlődik.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Ezen a lemezen minden törlődik. Előbb másolja át máshová, amit meg szeretne tartani.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Fele-fele</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Mennyi helyet kapjon a %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Éppen használatban van. Adja ki a Fájlokban, majd indítsa újra a telepítőt.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Egy nagyobb kötet része.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>A %1 megtartása és a %2 hozzáadása</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>A többi rendszer megtartása és a %1 hozzáadása</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Csak akkor érhető el, ha a Windows-ban van 40 GB szabad hely. Lásd: Ez a számítógép.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Csak akkor érhető el, ha módosította az Ez a számítógép lépésben látható Windows-beállításokat.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Semmi más nem törlődik erről a lemezről.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Semmi sem törlődik.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Ajánlott, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Lemezek kézi beállítása</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Legkisebb, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>A lemezen lévő rendszerek erről indulnak.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Ezek nem cserélhetők le</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Ebben a számítógépben egy lemez van (%1), rajta: %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Ebben a számítógépben egy lemez van (%1), és nincs rajta másik rendszer.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Ebben a számítógépben egy lemez van (%1), és más rendszerek is vannak rajta.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>A lemez mérete %1, rajta: %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>A lemez mérete %1, és nincs rajta másik rendszer.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>A lemez mérete %1, és más rendszerek is vannak rajta.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Ezen a régebbi típusú lemezen (MBR) nincs hely a további partícióknak, amelyekre szükség van (%1).</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Túl kicsi. A %1 helyigénye: %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>A teljes lemez használata</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Melyik partíció helyére kerüljön a %1?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Ön választja ki a partíciót. Az törlődik, a %1 kerül a helyére, a többi megmarad.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>A számítógép minden indításakor kiválaszthatja, melyiket használja. Semmi sem törlődik.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Ez a számítógép nem felel meg a(z) %1 telepítéséhez szükséges minimális követelményeknek. &lt;br/&gt;A telepítés nem folytatódhat.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>A telepítő nem tudta létrehozni a partíciót a következő lemezen: „%1”.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>A telepítőnek nem sikerült létrehoznia a partíciós táblát a következő lemezen: %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>A telepítő nem tudta törölni a(z) %1 partíciót.</translation>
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
            <translation>%1, titkosított</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Nincs hely indítópartíciónak.&lt;/b&gt; Ezen a lemezen már négy elsődleges partíció van. Töröljön egyet, vagy használjon egy partíciót a kiterjesztett partíción belül.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Törlődik: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Partíció hozzáadása</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS-indítóterület</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Válassza ki, mire való</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Törlés</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Nincs használatban</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI-indítófájlok</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI-rendszer</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Titkosítás</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Törlés és formázás</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>A Wild OS rendszerpartíciójával együtt jön létre ezen a BIOS-os számítógépen. Az indítóprogram egy része itt található.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>A Wild OS rendszerpartíciójával együtt jön létre. Azt tartalmazza, amire a számítógépnek a lemezjelszó beírása előtt van szüksége, ezért soha nincs titkosítva.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Új partícióhoz szükséges</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Új partíció</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Másik partíció (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Lemezek kézi beállítása</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Windowszal közös</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Méret</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Cserehely</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Minden módosítás visszavonása</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Ugyanazt a jelszót használja, mint a rendszer</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS-indítófájlok</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS-rendszer</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>%n új partíció jön létre.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>A Windows és a Wild OS is innen indul. A Wild OS hozzáadja a saját indítási bejegyzését, és semmi mást nem módosít.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>A Windows és a fájljai változatlanok maradnak.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows-adatok</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows-helyreállítás</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows számára fenntartva</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows-indítófájlok</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Törli a tartalmát, és tiszta lappal indul</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Az Ön fájljai (Home)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>indításhoz GPT-ről BIOS-os számítógépeken</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>csatolva itt: %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>a Wild OS számára ismeretlen fájlrendszer</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>még nincs formázva</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>akkor használatos, ha megtelt a memória</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>akkor használatos, ha megtelt a memória, titkosított</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 használatban</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Válassza ki, mire valók a lemez egyes részei.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Válassza ki, mire való az új partíció.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Szabad hely</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Változatlan marad</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Új</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Válassza ki a lemez egyik részét a Wild OS-rendszer számára.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Méret (GB)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Felhasználás: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>A Wild OS ennyi helyet szeretne a rendszerének: %1. Ez így is működik, de megtelhet.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Semmi sem törlődik, és %n új partíció jön létre.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Semmi sem törlődik.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>A Windows és a fájljai. Ha helyet szeretne csinálni mellette, lépjen vissza, és válassza „A Windows megtartása és a Wild OS hozzáadása” lehetőséget, vagy törölje itt a partíciót a Windows és a fájljai törléséhez.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>A telepítő nem tudta formázni a(z) %1 partíciót a következő lemezen: „%2”.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>A telepítő nem adminisztrátori jogokkal fut.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>A rendszer nem tartalmaz elég memóriát. Legalább %1 GiB szükséges.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Nincs elég lemezterület. Legalább %1 GiB szükséges.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Segítség a telepítéshez</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>A telepítés körülbelül 10 percig tart. A lemezen semmi sem változik, amíg az utolsó lépésben meg nem nyomja a Telepítés gombot, így előbb nyugodtan körülnézhet.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Nyelv és billentyűzet</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Válassza ki a billentyűire nyomtatott kiosztást, és próbálja ki a mezőben. Ez a lemezjelszó miatt fontos, amelyet minden más betöltése előtt kell beírni.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Ez a számítógép</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Ellenőrzi ezt a számítógépet. A borostyánsárga jel olyan beállítást mutat, amelyet a Windowsban módosítani kell, mielőtt a Wild OS mellé kerülhet. A Windows lecseréléséhez egyikre sincs szükség.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Az Ön beállításai</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Néhány kérdés arról, hogyan fogja használni ezt a számítógépet. Amit kihagy, az később beállítható a Beállításokban.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Telepítés helye</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Tartsa meg a Windowst, és ossza meg a lemezt, cserélje le a Windowst, vagy állítsa be a partíciókat saját maga.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Lemezjelszó</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Mindent zárol, amikor a számítógép ki van kapcsolva. A helyreállítási kulcs tartalék hozzáférés arra az esetre, ha elfelejtené a jelszót.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Utána</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>A számítógép újraindulása után a Wild OS megkérdezi a régiót, a Wi-Fi-t és a fiókot, és áthozhatja a fájljait a Windowsból.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Melyik a megfelelő számomra?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>A Windows megtartása és a Wild OS hozzáadása</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Akkor a legjobb, ha néha még szüksége van a Windowsra. Mindkettő a lemezen marad, és minden bekapcsoláskor kiválasztja, melyik induljon el. A Windows megtartja a fájljait, a Wild OS helye pedig a Windows szabad helyéből származik.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>A Windows lecserélése a Wild OS-re</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Akkor a legjobb, ha már nincs szüksége a Windowsra. A lemezen minden törlődik, ezért először másolja a fájljait USB-meghajtóra vagy online tárhelyre. A Wild OS a teljes lemezt megkapja.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Partíció lecserélése</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Akkor a legjobb, ha már készített partíciót a Wild OS-nek, vagy egy másik rendszer helyére szeretné. Kiválaszt egy partíciót, és csak az törlődik. Minden, amire a Wild OS-nek szüksége van, azon belülre kerül.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Lemezek kézi beállítása</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Azoknak, akik értenek a partíciókhoz: eldöntheti, mire való a lemez egyes része, mekkora legyen, és titkosítva legyen-e.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>A virtualizáció bekapcsolása</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>A Windows-programok a Windows egy másolatában futnak, amelyhez a processzor virtualizációja szükséges. Ez a számítógép belső vezérlőprogramjának egyik beállítása, abban a menüben, amely minden más elindulása előtt érhető el. A bekapcsolása semmi mást nem módosít.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Hogyan hívják</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V vagy SVM Mode. Általában az Advanced, a CPU Configuration vagy a Security részben található.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Indítsa újra a számítógépet. Induláskor nyomja meg azt a billentyűt, amelyet a Setup vagy a BIOS mellett mutat: ez gyakran az F2, a Delete, az F10 vagy az Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Keresse meg a virtualizáció beállítását, és állítsa Enabled értékre.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Mentsen és lépjen ki, általában az F10 billentyűvel, majd indítsa el újra ezt a telepítőt.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>A telepítő indítása UEFI módban</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Ez a telepítő a régi módon, legacy BIOS módban indult. A Wild OS így is gond nélkül települ, de az anti-cheatet használó játékokhoz korszerű módon, UEFI-vel és bekapcsolt Secure Boottal indított számítógép kell.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Indítsa újra a számítógépet csatlakoztatott USB-meghajtóval. Induláskor nyomja meg a rendszerindítási menü billentyűjét: ez gyakran az F12, az F11, az F8 vagy az Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Válassza az USB-meghajtó UEFI kezdetű bejegyzését.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Ha nincs UEFI bejegyzés, nyissa meg a belső vezérlőprogram beállításait (gyakran F2 vagy Delete), kapcsolja ki a CSM vagy a Legacy támogatást, mentsen, és próbálja újra.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>A BitLocker felfüggesztése a Windowsban</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>A BitLocker a Windows saját meghajtótitkosítása. Amíg be van kapcsolva, a Windowson kívül semmi sem tudja biztonságosan kisebbre venni a Windows-meghajtót, márpedig a Wild OS így csinál helyet. A felfüggesztés a Windows következő újraindításáig tart, utána a Windows magától visszakapcsolja.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Mielőtt hozzákezd</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Győződjön meg arról, hogy tudja a Microsoft-fiókja jelszavát, vagy megvan a BitLocker helyreállítási kulcsa. A Windows kérheti.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Indítsa újra a számítógépet, és indítsa el a Windowst.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Nyissa meg a Gépházat, majd az Adatvédelem és biztonság, majd az Eszköztitkosítás lapot. Egyes kiadásokban ehelyett keressen rá a Start menüben erre: „A BitLocker kezelése”.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Válassza a Védelem felfüggesztése lehetőséget (vagy kapcsolja ki az eszköztitkosítást), és erősítse meg.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>A Windowsból indítsa újra a gépet egyenesen ebbe a telepítőbe, majd nyomja meg az Ellenőrzés újra gombot.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>A gyors rendszerindítás kikapcsolása a Windowsban</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>A gyors rendszerindítás egy Windows-beállítás. Leállításkor a Windows valójában nem záródik be: az állapotát a lemezre menti, és a Windows-meghajtót használatban hagyja. Ha ezután egy másik rendszerből módosítják ezt a meghajtót, fájlok veszhetnek el vagy sérülhetnek meg. Kikapcsolt gyors rendszerindítással a Windows néhány másodperccel lassabban indul, és rendesen leáll.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Indítsa el a Windowst, és nyissa meg a Vezérlőpultot, majd a Hardver és hang, majd az Energiagazdálkodási lehetőségek lapot.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Válassza a bal oldalon „A főkapcsolók funkciójának megadása” lehetőséget.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Válassza „A jelenleg nem elérhető beállítások módosítása” lehetőséget.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Törölje a „Gyors rendszerindítás bekapcsolása” jelölését, és nyomja meg a Módosítások mentése gombot.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Állítsa le a Windowst, indítsa el újra ezt a telepítőt, és nyomja meg az Ellenőrzés újra gombot.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>A Windows teljes leállítása</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>A Windows legutóbb nem fejezte be a leállítást, ezért a meghajtója továbbra is használatban lévőként van megjelölve. A rendes leállítás ezt megszünteti.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Indítsa el a Windowst, és jelentkezzen be.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Tartsa lenyomva a Shift billentyűt, miközben a Start menüben a Leállítás lehetőséget választja.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Indítsa el újra ezt a telepítőt, és nyomja meg az Ellenőrzés újra gombot.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Hely felszabadítása a Windowsban</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>A Wild OS-nek 40 GB kell, amelyet a Windows-meghajtó szabad helyéből vesz el. A Windows megtartja, amit már használ.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Indítsa el a Windowst, és nyissa meg a Gépházat, majd a Rendszer, majd a Tárhely lapot.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Használja a Karbantartási javaslatokat, ürítse ki a Lomtárat, és helyezze át a nagy fájlokat, például a videókat egy másik meghajtóra.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Ha legalább 45 GB szabad, indítsa el újra ezt a telepítőt, és nyomja meg az Ellenőrzés újra gombot.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>A lemezjelszóról</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>A Wild OS titkosítja a saját részét a lemezen. A lemezjelszó vagy a helyreállítási kulcs nélkül a tartalma olvashatatlan, még annak is, aki kiveszi a lemezt.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>A helyreállítási kulcs</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Egy másik mód a lemez feloldására. A telepítés végén mentse USB-meghajtóra vagy írja le, és tartsa távol ettől a számítógéptől.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Titkosítás nélkül</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Kicsit gyorsabban indul, de bárki, akinél a számítógépe van, elolvashatja a fájljait.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>A telepítő naplója</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Bezárás</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB-meghajtó</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Ezt a meghajtót nem sikerült megnyitni. Próbáljon ki egy másikat.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS helyreállítási kulcs</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Ez feloldja annak a számítógépnek a lemezét, amelyre a Wild OS-t telepítette, ha a lemezjelszót valaha elfelejtenék. Ne azon a számítógépen tartsa, hanem máshol.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>A kulcsot nem sikerült erre a meghajtóra írni. Próbáljon ki egy másikat.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>A licenc másolatának mentése</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Szövegfájlok (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>A licencfájlt nem sikerült beolvasni.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>A licencet nem sikerült oda menteni. Próbáljon ki egy másik mappát vagy meghajtót.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU General Public License</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU General Public License, 3. verzió</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>3. verzió, 2007. június 29.</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>A teljes, változatlan szöveg. Csak angolul.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>A licencfájl hiányzik erről a rendszerről. A GNU General Public License itt olvasható: gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>A 15. és a 16. szakasz szól a garanciáról és a felelősségről. A Wild OS-szel együtt egy példány is telepítésre kerül.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Másolat mentése</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Bezárás</translation>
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
            <translation>Megtartott hely: %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Információk gyűjtése a rendszerről…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Az új partíciók egyike sem titkosítható. Lépjen vissza, és kapcsolja ki a titkosítást, vagy hozzon létre egy új Wild OS-rendszerpartíciót.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Nincs olyan lemez, amelyre a Wild OS telepíthető.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Nincs lemezjelszó, amellyel a lemez zárolható lenne.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Kimenet:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
A parancsnak nem volt kimenete.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Hibás paraméterek a feladat-hívásához.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>A(z) &lt;i&gt;%1&lt;/i&gt; parancs összeomlott.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>A(z) &lt;i&gt;%1&lt;/i&gt; parancsot nem sikerült befejezni %2 másodperc alatt.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>A(z) &lt;i&gt;%1&lt;/i&gt; parancsot nem sikerült elindítani.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>A(z) &lt;i&gt;%1&lt;/i&gt; parancs hibakóddal lépett ki: %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>A külső parancs összeomlott.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>A külső parancs nem fejeződött be.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>A külső parancsot nem sikerült elindítani.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>A külső parancs hibával fejeződött be.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Belső hiba a parancs végrehajtásakor.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Ez a lemez</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>A telepítő nem tudta átméretezni a(z) %1 partíciót a(z) „%2” lemezen.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>A telepítőnek nem sikerült a zászlók beállítása a partíción %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Lépések megjelenítése</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>Ezen a számítógépen még semmi sem változott.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Még semmi sem változott.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Ellenőrzés</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Ellenőrzés újra</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Vissza</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Telepítés</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Folytatás</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Újraindítás most</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>A telepítő bezárása</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>A Windows ezek módosítása nélkül is lecserélhető.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Fogadja el a Microsoft feltételeit, hogy a Windows közvetlenül a telepítés után beállítható legyen.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Később ez a Beállítások Windows-alkalmazások részében található.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Később ez a Beállítások Játék részében található.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Később ezek a Store-ban találhatók.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Az utolsó lépésig semmi sem változik a lemezen.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>A fiókot az újraindítás után hozza létre.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Hagyhatja futni, és később visszatérhet.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>A folytatáshoz mentse vagy írja le a kulcsot.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Újrakezdés</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>A folytatáshoz készítsen új USB-meghajtót.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Telepítés helye</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Telepítés</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>A Wild OS telepítése</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Segítség a választáshoz</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Segítség kérése</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Hibakeresési adatok</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>A telepítő bezárása</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Az Ön beállításai</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-programok</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Játékok</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Alkalmazások</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Kérdések</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Nyelv és billentyűzet</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Feltételek</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Ez a számítógép</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Lemezjelszó</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A Windows BitLockert használ</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A Windows gyors rendszerindítása be van kapcsolva</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A biztonságos rendszerindítás be van kapcsolva</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Akkumulátorról működik</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Telepítés előtt csatlakoztassa a számítógépet a hálózati áramhoz. Ha az akkumulátor félúton lemerül, a Wild OS nem fog elindulni.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Hálózati áramra csatlakoztatva</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A Windows nem állt le teljesen</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Van elég hely</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1 GB szabad a Windows (C:) meghajtón. A Wild OS-nek 40 GB kell.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A biztonságos rendszerindítás ki van kapcsolva</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>A Wild OS így is, úgy is működik. Nem kell módosítania.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>A Wild OS így is telepíthető. Nincs mit módosítani.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>A Windows (C:) majdnem megtelt</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>A Windowsban %1 GB szabad. A Wild OS-nek ebből 40 GB kell, hogy a Windows mellé kerülhessen.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>A %1 GB-os lemezen van hely. A Wild OS-nek 40 GB kell.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Nincs elég hely</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>A Wild OS-nek legalább 40 GB-os lemez kell. Az itteni legnagyobb %1 GB-os.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>A Windows saját meghajtótitkosítása. Függessze fel a Windowsban, hogy a meghajtója kisebbre vehető legyen.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Félálomban tartja a Windowst, ami károsíthatja a más rendszerből megnyitott fájlokat.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>A Wild OS működik vele, ezért hagyja bekapcsolva.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Hagyja a számítógépet a hálózati áramhoz csatlakoztatva, amíg a telepítés be nem fejeződik.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>A meghajtója még használatban lévőként van megjelölve, ezért egyelőre nem vehető kisebbre. Előbb állítsa le rendesen a Windowst.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Ez a számítógép legacy BIOS módban indul</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Ez az USB-meghajtó sérült</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Néhány fájl nem olvasható rajta, ezért a telepítés meghiúsulna. Töltse le újra a Wild OS-t, és készítsen új meghajtót.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Védje a fájljait</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Lemezjelszó</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Túl rövid</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Gyenge</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Közepes</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Jó</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Erős</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Írja be újra</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>A jelszavak egyeznek</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>A jelszavak még nem egyeznek</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Helyreállítási kulcs létrehozása</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>A Wild OS a lemez saját részét jelszóval zárolja, amelyet a számítógép minden indításakor meg kell adni.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>A lemez titkosítása</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Ajánlott. A jelszó nélkül senki sem tudja elolvasni, ami rajta van.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Bárki, akinél ez a számítógép van, vagy aki kiveszi belőle a lemezt, elolvashatja a fájljait.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Legalább 8 karaktert használjon.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Tartalék hozzáférés, ha elfelejti a jelszót. A végén mentheti vagy leírhatja.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Ha a jelszó és a helyreállítási kulcs is elvész, senki sem tudja visszaszerezni a fájljait, még mi sem.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Ha a jelszó elvész, senki sem tudja visszaszerezni a fájljait, még mi sem.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>A titkosítás később nem kapcsolható be újratelepítés nélkül.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>A Wild OS telepítve van</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Az Ön helyreállítási kulcsa</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Mentés USB-meghajtóra</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Leírtam</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Keresés újra</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>A helyreállítási kulcsot nem sikerült hozzáadni, ezért csak a lemezjelszó oldja fel a lemezt.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>A telepítés nem fejeződött be</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Még valami az újraindítás előtt. Tartsa ezt a kulcsot máshol, ne ezen a számítógépen.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Indítsa újra most. Ezután létrehozhatja a fiókját, és csatlakozhat a Wi-Fi-hez.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Vegye ki az USB-meghajtót, majd indítsa újra a számítógépet. Ezután létrehozhatja a fiókját, csatlakozhat a Wi-Fi-hez, és áthozhatja a fájljait.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Vegye ki az USB-meghajtót, majd indítsa újra a számítógépet. Ezután létrehozhatja a fiókját, és csatlakozhat a Wi-Fi-hez.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Feloldja a lemezt, ha elfelejti a jelszavát. Csak most az egyszer jelenik meg.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, csatlakoztatva</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Mentés ide</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>Nem található USB-meghajtó</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Csatlakoztasson egy másik USB-meghajtót, ne azt, amelyen a Wild OS van, majd nyomja meg a Keresés újra gombot.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Leírta a helyreállítási kulcsot.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>A helyreállítási kulcs az USB-meghajtóra lett mentve.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>A számítógép indításakor egy menüben választhat a Wild OS és a Windows között.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>A számítógép indításakor egy menüben választhat a Wild OS és a másik rendszer között.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>A telepítés a lemez előkészítése közben állt le. Az indítási menübe nem került semmi.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>A telepítés a lemez jelszavas zárolása közben állt le. Az indítási menübe nem került semmi.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>A telepítés a rendszerfájlok másolása közben állt le. Az indítási menübe nem került semmi.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>A telepítés a választásai alkalmazása közben állt le. Az indítási menübe nem került semmi.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>A telepítés az indítási menü beállítása közben állt le.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Mi volt a hiba</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Mit érdemes megpróbálni</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Használjon másik USB-portot, vagy készítse el újra az USB-meghajtót egy másik számítógépen, majd kezdje újra.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Kezdje újra. Ha ugyanott áll le, kérjen segítséget a wildos.io oldalon, és küldje el a naplót.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Minden részlet</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Mentve installation.log néven a munkamenet saját mappájába.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>A napló lépésről lépésre leírja, mit csinált a telepítő.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Napló megnyitása</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>A licenc nem lett elfogadva</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>A Wild OS csak azután települ, hogy az első oldalon lévő négyzet be van jelölve. Ezen a számítógépen semmi sem változott.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>A helyreállítási kulcsot nem sikerült hozzáadni</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>A telepítő elvesztette a lemezjelszót vagy a helyreállítási kulcsot, mielőtt hozzáadhatta volna a kulcsot.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>A telepítő nem talált titkosított partíciót, amelyhez hozzáadhatná.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>A cryptsetup nem tudta hozzáadni ehhez: {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>A Wild OS telepítése</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Rendszertelepítő</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>A Wild OS telepítése erre a számítógépre</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>telepítés;telepítő;calamares;beállítás;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Kiosztások keresése</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Nincs ennek megfelelő kiosztás: „%1”</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Válassza ki a nyelvet és a billentyűzetet</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>A Wild OS mostantól ezeket használja, a telepítés után is.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Nyelv</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Nyelvek keresése</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Nincs ennek megfelelő nyelv: „%1”</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Billentyűzet</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Próbálja ki a billentyűket</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Írjon be néhány betűt és szimbólumot, például: %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>A lemezjelszót ezzel a billentyűzettel kell beírni, ezért ellenőrizze a benne használt szimbólumokat.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Szabad szoftver, garancia nélkül</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Használhatja, másolhatja, módosíthatja és megoszthatja</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Olyan, amilyen, garancia nélkül</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Senki sem ígéri, hogy a Wild OS működni fog ezen a számítógépen, megfelel egy adott feladatra, vagy hibátlan.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>A készítőit nem terheli felelősség</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Folytatás előtt készítsen biztonsági másolatot</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>A telepítés módosítja a lemezét. Először másolja biztonságos helyre mindazt, amit nem engedhet meg magának, hogy elveszítsen.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>A teljes licenc elolvasása</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>A Wild OS ingyenes és nyílt forráskódú. Telepítés előtt itt olvasható, hogy ez mit jelent.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>A GNU General Public License 3-as vagy újabb verziója alatt jelent meg. Nincs díj, és nem kell fiók.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Ha fájlok vagy munka vész el, vagy egy számítógép nem indul el, a projekt és közreműködői a törvény által megengedett mértékig nem felelősek.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Elfogadom, hogy a Wild OS-re nincs garancia, és hogy a saját felelősségemre telepítem.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>A többi szoftverre a saját feltételei vonatkoznak: ilyen a Brave, a hardver-illesztőprogramok és minden, amit a Store-ból ad hozzá. A Windows-programokhoz saját Windows-licenc és a Microsoft feltételeinek elfogadása szükséges.</translation>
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
            <translation>Levelezés és Naptár</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Jegyzetek</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Az Ön beállításai</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-programok</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Játékok</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Alkalmazások</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>A Windows egy valódi másolata fut a háttérben, észrevétlenül. A programjai ugyanúgy megjelennek a Start menüben, mint bármely más alkalmazás.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Válassza ki, honnan származnak a játékai. A Wild OS telepíti ezeket az áruházakat, és bekapcsolja, amire szükségük van.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Szeretne Windows-programokat futtatni?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Ebben a számítógépben %1 GB memória van, ehhez pedig 8 GB kell, ezért itt nem kapcsolható be.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Szeretne játszani?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Előkészíti ezt a számítógépet a Steam használatára. A legtöbb windowsos játék itt Windows nélkül is fut.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Én választok</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Melyik böngészőt szeretné?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Hogyan fusson a Wild OS?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Teljes élmény</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Üveghatás, animációk és widgetek, sebességre hangolva. Legalább 8 GB memóriával a legjobb.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Memóriatakarékos</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Kevesebb háttérfolyamat, és a használaton kívüli memória tömörítése. Régebbi számítógépekhez a legjobb.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Alkalmas erre ez a számítógép?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Memória</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Ebben a számítógépben %1 GB van. 8 GB szükséges.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualizáció</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Bekapcsolva.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Ki van kapcsolva a számítógép belső vezérlőprogramjában. Először be kell kapcsolni, ez egy percig tart.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows-licenc</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Ez a számítógép Windows 11 Pro rendszerrel érkezett, ezért a saját licencét használjuk. Semmit sem kell vásárolnia.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Ez a számítógép Windows Home rendszerrel érkezett. A beállítás során meg kell adnia egy Windows 11 Pro-kulcsot.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Ez a számítógép Windows-licenccel érkezett, ezért azt használjuk. Ha az Windows Home rendszerhez való, a beállítás során meg kell adnia egy Windows 11 Pro-kulcsot.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Az Ön választásai</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>A Windows által használható memória</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Csak amíg meg van nyitva egy Windows-program</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Mikor legyen beállítva</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Körülbelül 35 perc a háttérben. Közben használhatja a számítógépet</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Közvetlenül a telepítés után</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Később indítom el</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Elfogadom a Microsoft licencfeltételeit a következőhöz: %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>A legnagyobb áruház. A legtöbb itt kapható windowsos játék módosítás nélkül fut a Wild OS rendszeren.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games és GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Mindkettő egy helyen, a Heroic alkalmazásban.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Korszerű módon indítva</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Régi módon indítva</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Ez a telepítő UEFI módban indult.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Biztonságos rendszerindítás</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Kikapcsolva. A Wild OS a telepítés után lépésről lépésre segít a bekapcsolásában.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Biztonsági chip</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Ebben a számítógépben van TPM 2.0 chip.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Ezekhez a játékokhoz TPM 2.0 chip kell, és ebben a számítógépben nincs ilyen.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Nem</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Igen</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Dokumentumok</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Táblázatok</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Prezentációk</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>E-mailek, események, személyek és feladatok</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Gyors jegyzetek és listák</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Öt kérdés. Bármelyik válasz módosítható később a Beállításokban.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Kapcsolja ki, amit nem szeretne. A Store-ban minden elérhető marad.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Ilyen például a Microsoft Office, a háttérben futó valódi Windows segítségével. 45 GB lemezterület és egy Windows 11 Pro-licenc kell hozzá.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Szeretné a Wild OS irodai alkalmazásait?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Levelezés és Naptár, valamint Jegyzetek. A Zene, a Videók, a PDF és a Capture mindenképpen települ.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Mind</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Nincs</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>A Brave be van építve, és letiltja a hirdetéseket és a nyomkövetőket.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>Az első bejelentkezéskor települ, és ez lesz az alapértelmezett böngésző: %1.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Ezen a számítógépen nem található. A beállítás közben meg kell adni egy Windows 11 Pro-kulcsot.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>A Microsoft feltételeinek elolvasása</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Anti-cheatet használó online játékok</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Néhány csak olyan számítógépen indul el, amely bizonyítani tudja, hogy nem módosították illetéktelenül. Ez felkészíti rájuk a számítógépet.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Alkalmas ez a számítógép az anti-cheatre?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Az anti-cheat legacy módban soha nem működhet. Előbb indítsa újra a telepítőt UEFI módban.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>A 32 bites támogatás, amelyre a Steamnek és sok játéknak szüksége van, automatikusan bekapcsol.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Lemez előkészítése</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>A lemez előkészítése</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Titkosítás</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>A lemez zárolása a jelszavával</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Rendszerfájlok</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>A rendszerfájlok másolása</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Beállítások</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Indítási menü</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Az indítási menü beállítása</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Ez a lépés még folyamatban van. Egyes számítógépeken ez néhány percig tart.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Ez a lépés még folyamatban van, eddig %n perce. Egyes számítógépeken ez néhány percig tart.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>A Wild OS telepítése</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Körülbelül 10 percig tart. Magára hagyhatja, és később visszajöhet.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Befejezés</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>A hátralévő idő kiszámítása</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Körülbelül egy perc van hátra</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Körülbelül %n perc van hátra</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>A telepítés folyamata</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Ki</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Kész</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Most</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Utolsó</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Következő</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>A nyelv, a billentyűzet és a választásai alkalmazása</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Minden itt kezdődik</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Nyomja meg a Windows billentyűt, és kezdjen el gépelni. A Start megtalálja az alkalmazásokat, fájlokat és beállításokat ezen a számítógépen, és amit beír, az nem hagyja el a gépet.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Beépített levelezés és naptár</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Adja hozzá egyszer az e-mail-fiókjait, és az üzenetek, események és személyek egy helyen lesznek.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Nyissa meg a meglévő fájljait</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>A Tables, a Write és a Slides megnyitja és menti az Excel-, Word- és PowerPoint-fájlokat.</translation>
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
            <translation>Telepítésre kész</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, nincs titkosítva</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Hová</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Másik rendszer</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Törlődik</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Semmi</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Minden ezen a lemezen</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Módosítás</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Anti-cheat</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-programok</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 és irodai alkalmazások (5-ből %2)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Tartalma</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Bejelentkezés után</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, beállítás a háttérben</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Nincs más beállítanivaló</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Ez az utolsó lépés, mielőtt bármi megváltozna a lemezen.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, irodai alkalmazások nélkül</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 és az összes irodai alkalmazás</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, memóriatakarékos</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, teljes élmény</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>A Windows mellett, amelynek új mérete: %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>A másik rendszer mellett, amelynek új mérete: %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Ennek a helyére: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>A Windows helyett</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>A teljes lemez</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Az Ön által beállított partíciók</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, titkosított</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Beleértve a Windowst, valamint annak összes fájlját és programját.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Beleértve a másik rendszert és annak összes fájlját.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Nyelv</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, %2 billentyűzet</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Körülbelül 10 percig tart. Hagyja a számítógépet a hálózati áramhoz csatlakoztatva.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>A számítógép ellenőrzése.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>A Wild OS nem telepíthető erre a számítógépre</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Ez a számítógép</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Egy dolgot módosítani kell a Windowsban, mielőtt a Wild OS mellé kerülhet. A Windows lecseréléséhez nem kell módosítani semmit.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Két dolgot módosítani kell a Windowsban, mielőtt a Wild OS mellé kerülhet. A Windows lecseréléséhez egyikre sincs szükség.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Három dolgot módosítani kell a Windowsban, mielőtt a Wild OS mellé kerülhet. A Windows lecseréléséhez egyikre sincs szükség.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Egy dolog a figyelmét igényli.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Minden készen áll a Wild OS-hez.</translation>
        </message>
    </context>
</TS>
