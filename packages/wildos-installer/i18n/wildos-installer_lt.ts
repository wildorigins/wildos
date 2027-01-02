<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="lt">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Uždaryti diegimo programą?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Niekas, ką čia pasirinkote, nebus įrašyta, o diskas liks toks, koks yra.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Klaida</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Diegimas nepavyko</translation>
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
            <translation>%1 jau įdiegta šiame diske. Įdiegus dar kartą, naujas diegimas pakeis ją ir visa kita, kas yra diske.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Paleidyklę įdiegti į:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Paleisties skaidinys:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Be sukeitimų skaidinio</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Vietoj %1 įdiegti %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Įdiegti vietoj skaidinio</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Diskas</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Sukeitimų failas</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Šiame atminties įrenginyje jau yra operacinė sistema, bet skaidinių lentelė &lt;strong&gt;%1&lt;/strong&gt; yra kitokia nei reikiama &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Dalį šio disko naudoja tiesioginis seansas, todėl Wild OS negali jo keisti. Pasirinkite kitą diską.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Šis diskas priklauso RAID rinkiniui, kuris neveikia, todėl Wild OS negali jo keisti. Pasirinkite kitą diską.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Šiame kompiuteryje radome %1 diegimą, bet %2 negali padaryti vietos šalia jo. Gali trūkti laisvos vietos arba diskas gali būti užrakintas naudojant „BitLocker“.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Šiame kompiuteryje radome kitų sistemų, bet %1 negali padaryti vietos šalia jų.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Kur įdiegti %1?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>kitos sistemos</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 ir „Windows“ programoms reikia %2. Skirkite %1 daugiau vietos arba išjunkite „Windows“ programas žingsnyje „Jūsų sąranka“.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 ir visi ten esantys failai ištrinami.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 ir ten esantys failai (%2) ištrinami.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 gauna %2 sau ir „Windows“ programoms bei %3 jūsų failams.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 gauna %2 sau ir %3 jūsų failams.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 gauna visą diską. %2 ir visi šios sistemos failai ištrinami.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 gauna visą diską. Kitos sistemos ir visi jų failai ištrinami.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 pasilieka %2 ir šiandien naudoja %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 reikia %2. Skirkite daugiau vietos.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Pasirinkite skaidinius ir kam kiekvienas skirtas. Patyrusiems naudotojams.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Pirmiausia nukopijuokite viską, ką norite išsaugoti.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Ištrinama viskas, kas yra diske, įskaitant jame jau esantį %1 diegimą ir jūsų failus.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Ištrinama viskas, kas yra diske.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Ištrinama viskas, kas yra šiame diske, įskaitant %1 ir visus šios sistemos failus bei programas. Pirmiausia nukopijuokite viską, ką norite išsaugoti.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Ištrinama viskas, kas yra šiame diske, įskaitant %1 ir šios sistemos failus bei programas (%2). Pirmiausia nukopijuokite viską, ką norite išsaugoti.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Ištrinama viskas, kas yra šiame diske.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Ištrinama viskas, kas yra šiame diske. Pirmiausia nukopijuokite viską, ką norite išsaugoti.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Po pusę</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Kiek vietos skirti %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Šiuo metu naudojamas. Išstumkite jį programoje „Failai“ ir vėl paleiskite diegimo programą.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Tai didesnio tomo dalis.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Palikti %1 ir pridėti %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Palikti kitas sistemas ir pridėti %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Nepasiekiama, kol „Windows“ neturi 40 GB laisvos vietos. Žr. „Šis kompiuteris“.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Nepasiekiama, kol nepakeisti „Windows“ nustatymai, nurodyti žingsnyje „Šis kompiuteris“.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Daugiau nieko šiame diske neištrinama.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Niekas neištrinama.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Rekomenduojama, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskų nustatymas patiems</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Mažiausiai, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Šiame diske esančios sistemos paleidžiamos iš jo.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Šių pakeisti negalima</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Šiame kompiuteryje yra vienas %1 diskas, jame yra %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Šiame kompiuteryje yra vienas %1 diskas, jame nėra kitos sistemos.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Šiame kompiuteryje yra vienas %1 diskas, jame yra kitų sistemų.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Tai %1 diskas, jame yra %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Tai %1 diskas, jame nėra kitos sistemos.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Tai %1 diskas, jame yra kitų sistemų.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Šiame senesnio tipo diske (MBR) nėra vietos papildomiems skaidiniams, kurių reikia %1.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Per mažas. %1 reikia %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Naudoti visą diską</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Kurį skaidinį turi pakeisti %1?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Skaidinį pasirenkate jūs. Jis ištrinamas, jo vietą užima %1, o kiti lieka.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Kaskart paleisdami kompiuterį pasirenkate, kurią sistemą naudoti. Niekas neištrinama.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Šis kompiuteris netenkina minimalių %1 diegimo reikalavimų.&lt;br/&gt;Diegimas negali būti tęsiamas.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Diegimo programai nepavyko sukurti skaidinio diske '%1'.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Diegimo programai nepavyko %1 sukurti skaidinių lentelės.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Diegimo programai nepavyko ištrinti skaidinio %1.</translation>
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
            <translation>%1, užšifruota</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Nėra vietos paleisties skaidiniui.&lt;/b&gt; Šiame diske jau yra keturi pagrindiniai skaidiniai. Panaikinkite vieną arba naudokite skaidinį išplėstiniame skaidinyje.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Bus ištrinta: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Pridėti skaidinį</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS paleisties sritis</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Pasirinkite, kam jis skirtas</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Naikinti</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Nenaudoti</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI paleisties failai</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI sistema</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Šifruoti</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Ištrinti ir formatuoti</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Sukuriamas kartu su Wild OS sistemos skaidiniu šiame BIOS kompiuteryje. Paleisties programa čia laiko savo dalį.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Sukuriamas kartu su Wild OS sistemos skaidiniu. Jame yra tai, ko kompiuteriui reikia prieš įvedant disko slaptažodį, todėl jis niekada nešifruojamas.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Reikalingas naujam skaidiniui</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Naujas skaidinys</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Kitas skaidinys (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskų nustatymas patiems</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Bendras su „Windows“</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Dydis</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Sukeitimų sritis</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Anuliuoti visus pakeitimus</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Naudoja tą patį slaptažodį kaip ir sistema</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS paleisties failai</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS sistema</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Bus sukurtas %n naujas skaidinys.</numerusform>
                <numerusform>Bus sukurti %n nauji skaidiniai.</numerusform>
                <numerusform>Bus sukurta %n naujų skaidinių.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Iš čia paleidžiamos ir „Windows“, ir Wild OS. Wild OS prideda savo paleisties įrašą ir nieko daugiau nekeičia.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>„Windows“ ir jos failai lieka tokie, kokie yra.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>„Windows“ duomenys</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>„Windows“ atkūrimas</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Rezervuota „Windows“</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>„Windows“ paleisties failai</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Ištrina viską, kas jame yra, ir pradeda iš naujo</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Jūsų failai (Home)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>paleidimui iš GPT kompiuteriuose su BIOS</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>prijungta prie %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>nėra failų sistemos, kurią atpažintų Wild OS</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>dar nesuformatuota</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>naudojama, kai atmintis pilna</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>naudojama, kai atmintis pilna, užšifruota</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Naudojama %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Pasirinkite, kam skirta kiekviena disko dalis.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Pasirinkite, kam skirtas naujas skaidinys.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Laisva vieta</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Palikti kaip yra</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Naujas</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Pasirinkite vieną disko dalį Wild OS sistemai.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Dydis (GB)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Paskirtis: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS savo sistemai nori %1. Tai veiks, bet vieta gali užsipildyti.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Niekas nebus ištrinta ir bus sukurtas %n naujas skaidinys.</numerusform>
                <numerusform>Niekas nebus ištrinta ir bus sukurti %n nauji skaidiniai.</numerusform>
                <numerusform>Niekas nebus ištrinta ir bus sukurta %n naujų skaidinių.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Niekas nebus ištrinta.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>„Windows“ ir jos failai. Kad padarytumėte vietos šalia, grįžkite ir pasirinkite „Palikti Windows ir pridėti Wild OS“ arba panaikinkite šį skaidinį čia, kad jį ištrintumėte.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Diegimo programai nepavyko formatuoti „%2“ disko skaidinio %1.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Diegimo programa yra vykdoma be administratoriaus teisių.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Sistemai neužtenka darbinės atminties. Reikia bent %1 GiB.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Neužtenka vietos diske. Reikia bent %1 GiB.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Diegimo pagalba</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Diegimas trunka apie 10 minučių. Diske niekas nepasikeis, kol paskutiniame žingsnyje nepaspausite „Įdiegti“, todėl pirmiausia galite apsidairyti.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Kalba ir klaviatūra</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Pasirinkite išdėstymą, kuris nurodytas ant jūsų klavišų, ir išbandykite jį laukelyje. Tai svarbu disko slaptažodžiui, kurį įvedate prieš įkeliant visa kita.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Šis kompiuteris</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Patikrina šį kompiuterį. Gintarinis ženklas žymi nustatymą, kurį reikia pakeisti sistemoje „Windows“, kad Wild OS galėtų veikti šalia jos. Diegiant vietoj „Windows“ nereikia nė vieno iš jų.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Jūsų sąranka</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Keli klausimai apie tai, kaip naudosite šį kompiuterį. Viską, ką praleisite, galėsite nustatyti vėliau Nustatymuose.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Diegimo vieta</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Palikite „Windows“ ir pasidalykite disku, įdiekite vietoj jos arba nustatykite skaidinius patys.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disko slaptažodis</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Užrakina viską, kai kompiuteris išjungtas. Atkūrimo raktas yra atsarginė prieiga, jei pamirštumėte slaptažodį.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Vėliau</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Kompiuteriui pasileidus iš naujo, Wild OS paklaus regiono, Wi-Fi ir paskyros bei galės perkelti jūsų failus iš „Windows“.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Kuris variantas man tinka?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Palikti „Windows“ ir pridėti Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Geriausia, jei „Windows“ jums dar kartais reikia. Abi sistemos lieka diske, ir kaskart įjungdami kompiuterį pasirenkate, kurią paleisti. „Windows“ išsaugo savo failus, o Wild OS skiriama vieta paimama iš laisvos „Windows“ vietos.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Vietoj „Windows“ įdiegti Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Geriausia, jei „Windows“ jums nebereikia. Viskas diske ištrinama, todėl pirmiausia nukopijuokite failus į USB diską arba internetinę saugyklą. Wild OS gauna visą diską.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Pakeisti skaidinį</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Geriausia, jei jau sukūrėte skaidinį Wild OS arba norite jos vietoj kitos sistemos. Pasirenkate vieną skaidinį ir ištrinamas tik jis. Viskas, ko reikia Wild OS, telpa jo viduje.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskų nustatymas patiems</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Išmanantiems apie skaidinius: nuspręskite, kam skirta kiekviena disko dalis, koks jos dydis ir ar ji užšifruota.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Virtualizavimo įjungimas</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>„Windows“ programos veikia „Windows“ kopijoje, kuriai reikia procesoriaus virtualizavimo. Tai nustatymas kompiuterio programinėje aparatinėje įrangoje, tai yra meniu, kurį kompiuteris rodo prieš ką nors paleisdamas. Jį įjungus niekas kitas nepasikeičia.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Kaip tai vadinama</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V arba SVM Mode. Paprastai tai rasite skyriuje Advanced, CPU Configuration arba Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Paleiskite kompiuterį iš naujo. Kol jis paleidžiamas, paspauskite klavišą, rodomą prie Setup arba BIOS, dažnai F2, Delete, F10 arba Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Raskite virtualizavimo nustatymą ir pasirinkite reikšmę Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Įrašykite ir išeikite, paprastai klavišu F10, tada vėl paleiskite šią diegimo programą.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Diegimo programos paleidimas UEFI režimu</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Ši diegimo programa paleista senuoju būdu, senuoju BIOS režimu (legacy). Wild OS taip įdiegti galima, tačiau žaidimams su anti-cheat reikia kompiuterio, paleisto šiuolaikiniu būdu, tai yra UEFI režimu su Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Paleiskite kompiuterį iš naujo su įkišta USB atmintine. Kol jis paleidžiamas, paspauskite įkrovos meniu klavišą, dažnai F12, F11, F8 arba Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Pasirinkite USB atmintinės įrašą, prasidedantį UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Jei UEFI įrašo nėra, atidarykite programinės aparatinės įrangos nustatymus (dažnai F2 arba Delete), išjunkite CSM arba Legacy Support, įrašykite ir bandykite dar kartą.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>„BitLocker“ pristabdymas sistemoje „Windows“</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>„BitLocker“ yra pačios „Windows“ diskų šifravimas. Kol jis įjungtas, niekas už „Windows“ ribų negali saugiai sumažinti „Windows“ disko, o būtent taip Wild OS padaro vietos. Pristabdymas galioja iki kito „Windows“ paleidimo iš naujo, tada „Windows“ pati vėl jį įjungia.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Prieš jums pradedant</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Įsitikinkite, kad žinote „Microsoft“ paskyros slaptažodį arba turite „BitLocker“ atkūrimo raktą. „Windows“ gali jo paprašyti.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Paleiskite kompiuterį iš naujo ir paleiskite „Windows“.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Atidarykite „Parametrai“, tada „Privatumas ir sauga“, tada „Įrenginio šifravimas“. Kai kuriuose leidimuose vietoj to pradžios meniu ieškokite „Tvarkyti BitLocker“.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Pasirinkite „Sustabdyti apsaugą“ (arba išjunkite „Įrenginio šifravimas“) ir patvirtinkite.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Iš „Windows“ paleiskite kompiuterį iš naujo tiesiai į šią diegimo programą, tada paspauskite „Tikrinti dar kartą“.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Greitojo paleidimo išjungimas sistemoje „Windows“</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Greitasis paleidimas yra „Windows“ parametras. Kai išjungiate kompiuterį, „Windows“ iš tikrųjų neužsidaro: ji įrašo save į diską ir palieka „Windows“ diską naudojamą. Tada keičiant tą diską iš kitos sistemos failai gali būti prarasti arba sugadinti. Išjungus greitąjį paleidimą, „Windows“ pasileidžia keliomis sekundėmis lėčiau ir tinkamai išsijungia.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Paleiskite „Windows“ ir atidarykite „Valdymo skydas“, tada „Aparatūra ir garsas“, tada „Energijos vartojimo parinktys“.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Kairėje pasirinkite „Pasirinkti, ką atlieka maitinimo mygtukai“.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Pasirinkite „Keisti parametrus, kurie šiuo metu nepasiekiami“.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Panaikinkite „Įjungti greitąjį paleidimą“ žymėjimą ir paspauskite „Įrašyti keitimus“.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Išjunkite „Windows“, vėl paleiskite šią diegimo programą ir paspauskite „Tikrinti dar kartą“.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Visiškas „Windows“ išjungimas</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Praėjusį kartą „Windows“ nebaigė išsijungti, todėl jos diskas vis dar pažymėtas kaip naudojamas. Tinkamai ją išjungus, ši žyma panaikinama.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Paleiskite „Windows“ ir prisijunkite.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Laikykite nuspaudę klavišą „Shift“, kol pradžios meniu pasirenkate „Išjungti“.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Vėl paleiskite šią diegimo programą ir paspauskite „Tikrinti dar kartą“.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Vietos atlaisvinimas sistemoje „Windows“</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS reikia 40 GB, kurie paimami iš laisvos vietos „Windows“ diske. „Windows“ pasilieka tai, ką jau naudoja.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Paleiskite „Windows“ ir atidarykite „Parametrai“, tada „Sistema“, tada „Saugykla“.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Naudokite „Valymo rekomendacijos“, ištuštinkite šiukšlinę ir perkelkite didelius failus, pvz., vaizdo įrašus, į kitą diską.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Kai bus bent 45 GB laisvos vietos, vėl paleiskite šią diegimo programą ir paspauskite „Tikrinti dar kartą“.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>Apie disko slaptažodį</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS užšifruoja savo disko dalį. Be disko slaptažodžio arba atkūrimo rakto jos turinio negali perskaityti niekas, net ir išėmęs diską.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Atkūrimo raktas</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Antras būdas atrakinti diską. Diegimo pabaigoje įrašykite jį į USB atmintinę arba užsirašykite ir laikykite atokiau nuo šio kompiuterio.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Nešifravimas</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Paleidžiama šiek tiek greičiau, bet kiekvienas, turintis jūsų kompiuterį, gali perskaityti jūsų failus.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Diegimo programos žurnalas</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Uždaryti</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB diskas</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Nepavyko atidaryti to disko. Išbandykite kitą.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS atkūrimo raktas</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Jis atrakina kompiuterio, kuriame įdiegėte Wild OS, diską, jei jo disko slaptažodis būtų pamirštas. Laikykite jį kitoje vietoje, ne tame kompiuteryje.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Nepavyko įrašyti rakto į tą diską. Išbandykite kitą.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Įrašyti licencijos kopiją</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Tekstiniai failai (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Nepavyko perskaityti licencijos failo.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Nepavyko ten įrašyti licencijos. Išbandykite kitą aplanką arba diską.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU bendroji viešoji licencija</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU bendroji viešoji licencija, 3 versija</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>3 versija, 2007 m. birželio 29 d.</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Visas nepakeistas tekstas. Tik anglų kalba.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>Šioje sistemoje nėra licencijos failo. GNU bendrąją viešąją licenciją rasite adresu gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>15 ir 16 skyriuose aptariama garantija ir atsakomybė. Kopija įdiegiama kartu su Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Įrašyti kopiją</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Uždaryti</translation>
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
            <translation>Vieta, paliekama %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Renkama informacija apie sistemą…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Nė vieno iš naujų skaidinių negalima užšifruoti. Grįžkite ir išjunkite šifravimą arba sukurkite naują Wild OS sistemos skaidinį.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Nėra disko, į kurį būtų galima įdiegti Wild OS.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Nėra disko slaptažodžio, kuriuo būtų galima užrakinti diską.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Išvestis:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Nebuvo jokios išvesties iš komandos.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Blogi parametrai proceso užduoties iškvietai.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Komanda &lt;i&gt;%1&lt;/i&gt; užstrigo.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Nepavyko per %2 sek. pabaigti komandos &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Nepavyko paleisti komandos &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Komanda &lt;i&gt;%1&lt;/i&gt; pabaigta su išėjimo kodu %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Išorinė komanda užstrigo.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Nepavyko pabaigti išorinės komandos.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Nepavyko paleisti išorinės komandos.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Išorinė komanda pabaigta su klaidomis.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Paleidžiant komandą, įvyko vidinė klaida.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Šis diskas</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Diegimo programai nepavyko pakeisti skaidinio %1 dydžio diske '%2'.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Diegimo programai nepavyko nustatyti vėliavėlių skaidinyje %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Parodyti, kaip</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>Šiame kompiuteryje dar niekas nepasikeitė.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Dar niekas nepasikeitė.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Tikrinama</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Tikrinti dar kartą</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Atgal</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Įdiegti</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Tęsti</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Paleisti iš naujo dabar</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Uždaryti diegimo programą</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Vis tiek galite įdiegti Wild OS vietoj „Windows“ nekeisdami šių nustatymų.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Sutikite su „Microsoft“ sąlygomis, kad „Windows“ būtų nustatyta iškart po diegimo.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Vėliau tai rasite Nustatymuose, dalyje „Windows“ programos.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Vėliau tai rasite Nustatymuose, dalyje Žaidimai.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Vėliau jas rasite Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Iki paskutinio žingsnio diske niekas nesikeičia.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Paskyrą sukursite paleidę iš naujo.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Galite palikti diegimą veikti ir grįžti vėliau.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Norėdami tęsti, įrašykite raktą arba užsirašykite jį.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Pradėti iš pradžių</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Norėdami tęsti, sukurkite naują USB atmintinę.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Diegimo vieta</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Įdiegti</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Įdiegti Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Padėti pasirinkti</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Gauti pagalbos</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Derinimo informacija</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Uždaryti diegimo programą</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Jūsų sąranka</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>„Windows“ programos</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Žaidimai</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Programos</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Klausimai</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Kalba ir klaviatūra</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Sąlygos</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Šis kompiuteris</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disko slaptažodis</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>„Windows“ naudoja „BitLocker“</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>„Windows“ greitasis paleidimas įjungtas</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Saugusis įkrovimas įjungtas</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Naudojama baterija</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Prieš diegdami prijunkite kompiuterį prie maitinimo. Jei baterija išsikraus įpusėjus, Wild OS nepasileis.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Prijungta prie maitinimo</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>„Windows“ nebuvo visiškai išjungta</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Vietos pakanka</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Diske „Windows (C:)“ laisva %1 GB. Wild OS reikia 40 GB.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Saugusis įkrovimas išjungtas</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS veikia abiem atvejais. Nieko keisti nereikia.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS galima įdiegti ir taip. Nieko keisti nereikia.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Diskas „Windows (C:)“ beveik pilnas</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Sistemoje „Windows“ laisva %1 GB. Kad Wild OS galėtų veikti šalia „Windows“, jai reikia 40 GB iš šios vietos.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Jūsų %1 GB diske vietos yra. Wild OS reikia 40 GB.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Nepakanka vietos</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS reikia bent 40 GB disko. Didžiausias čia esantis diskas yra %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Pačios „Windows“ diskų šifravimas. Sustabdykite jį sistemoje „Windows“, kad jos diską būtų galima sumažinti.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Jis palieka „Windows“ pusiau užmigdytą, o tai gali sugadinti iš kitos sistemos atidarytus failus.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS su juo veikia, todėl palikite jį įjungtą.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Neatjunkite kompiuterio nuo maitinimo, kol diegimas nebus baigtas.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Jos diskas vis dar pažymėtas kaip naudojamas, todėl jo kol kas negalima sumažinti. Pirmiausia tinkamai išjunkite „Windows“.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Šis kompiuteris paleidžiamas legacy BIOS režimu</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Ši USB atmintinė sugadinta</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Kai kurių joje esančių failų nepavyksta perskaityti, todėl diegimas nepavyktų. Atsisiųskite „Wild OS“ iš naujo ir sukurkite naują atmintinę.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Apsaugokite savo failus</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disko slaptažodis</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Per trumpas</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Silpnas</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Vidutinis</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Geras</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Stiprus</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Įveskite dar kartą</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Slaptažodžiai sutampa</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Slaptažodžiai dar nesutampa</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Sukurti atkūrimo raktą</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS užrakina savo disko dalį slaptažodžiu, kurį įvedate kaskart paleisdami kompiuterį.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Šifruoti šį diską</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Rekomenduojama. Be slaptažodžio niekas negali perskaityti, kas jame yra.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Kiekvienas, kas turi šį kompiuterį arba išima jo diską, gali skaityti jūsų failus.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Naudokite bent 8 simbolius.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Atsarginė prieiga, jei pamiršite slaptažodį. Pabaigoje jį įrašysite arba užsirašysite.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Jei prarasite ir slaptažodį, ir atkūrimo raktą, niekas negalės atgauti jūsų failų, net ir mes.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Jei prarasite slaptažodį, niekas negalės atgauti jūsų failų, net ir mes.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Vėliau šifravimo įjungti negalima neįdiegus iš naujo.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS įdiegta</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Jūsų atkūrimo raktas</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Įrašyti į USB atmintinę</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Užsirašiau</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Ieškoti dar kartą</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Nepavyko pridėti atkūrimo rakto, todėl diską atrakina tik disko slaptažodis.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Diegimas nebaigtas</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Dar vienas dalykas prieš paleidžiant iš naujo. Laikykite šį raktą kitur, ne šiame kompiuteryje.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Dabar paleiskite iš naujo. Tada sukursite paskyrą ir prisijungsite prie Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Ištraukite USB atmintinę ir paleiskite iš naujo. Tada sukursite paskyrą, prisijungsite prie Wi-Fi ir perkelsite savo failus.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Ištraukite USB atmintinę ir paleiskite iš naujo. Tada sukursite paskyrą ir prisijungsite prie Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Jis atrakina diską, jei pamirštate slaptažodį. Rodomas tik šį vienintelį kartą.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, prijungta</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Įrašyti čia</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB atmintinė nerasta</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Prijunkite kitą USB atmintinę, ne tą, kurioje yra Wild OS, tada paspauskite „Ieškoti dar kartą“.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Atkūrimo raktą užsirašėte.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Atkūrimo raktas įrašytas į USB atmintinę.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Paleidžiant kompiuterį, meniu galima pasirinkti Wild OS arba „Windows“.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Paleidžiant kompiuterį, meniu galima pasirinkti Wild OS arba kitą sistemą.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Diegimas sustojo ruošiant diską. Į paleisties meniu nieko nepridėta.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Diegimas sustojo užrakinant diską jūsų slaptažodžiu. Į paleisties meniu nieko nepridėta.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Diegimas sustojo kopijuojant sistemos failus. Į paleisties meniu nieko nepridėta.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Diegimas sustojo taikant jūsų pasirinkimus. Į paleisties meniu nieko nepridėta.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Diegimas sustojo nustatant paleisties meniu.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Kas nepavyko</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Ką išbandyti</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Naudokite kitą USB prievadą arba iš naujo paruoškite atmintinę kitame kompiuteryje, tada pradėkite iš pradžių.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Pradėkite iš pradžių. Jei diegimas sustos toje pačioje vietoje, paprašykite pagalbos svetainėje wildos.io ir atsiųskite žurnalą.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Visa informacija</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Įrašyta kaip installation.log šio seanso asmeniniame aplanke.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Žurnale žingsnis po žingsnio nurodoma, ką atliko diegimo programa.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Atidaryti žurnalą</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Licencija nepriimta</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS įdiegiama tik pažymėjus langelį pirmajame puslapyje. Šiame kompiuteryje niekas nebuvo pakeista.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Nepavyko pridėti atkūrimo rakto</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Diegimo programa prarado disko slaptažodį arba atkūrimo raktą prieš spėdama pridėti raktą.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Diegimo programa nerado užšifruoto skaidinio, prie kurio būtų galima pridėti raktą.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup nepavyko pridėti jo prie {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Įdiegti Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Sistemos diegimo programa</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Įdiegti Wild OS šiame kompiuteryje</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>įdiegti;diegimas;diegimo programa;calamares;sąranka;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Ieškoti išdėstymų</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Nėra „%1“ atitinkančio išdėstymo</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Pasirinkite kalbą ir klaviatūrą</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS jas naudos nuo šiol, taip pat ir įdiegta.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Kalba</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Ieškoti kalbų</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Nėra „%1“ atitinkančios kalbos</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Klaviatūra</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Išbandykite klavišus</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Įveskite kelias raides ir simbolius, pavyzdžiui, %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Disko slaptažodis įvedamas šia klaviatūra, todėl patikrinkite jame naudojamus simbolius.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Laisvoji programinė įranga be garantijos</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Galite naudoti, kopijuoti, keisti ir bendrinti</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Pateikiama tokia, kokia yra, be garantijos</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Niekas nežada, kad Wild OS veiks šiame kompiuteryje, tiks konkrečiam darbui ar bus be klaidų.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Jos kūrėjai neprisiima atsakomybės</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Prieš tęsdami sukurkite atsarginę kopiją</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Diegimas pakeičia jūsų diską. Pirmiausia nukopijuokite į saugią vietą viską, ko negalite prarasti.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Skaityti visą licenciją</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS yra nemokama ir atvirojo kodo. Štai ką tai reiškia prieš ją įdiegiant.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Išleista pagal GNU General Public License, 3 arba naujesnę versiją. Be mokesčio ir be paskyros.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Jei prarandami failai ar darbas arba kompiuteris nepasileidžia, projektas ir jo talkininkai neatsako tiek, kiek leidžia įstatymai.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Sutinku, kad Wild OS pateikiama be garantijos ir kad ją diegiu savo rizika.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Kitai programinei įrangai galioja jos pačios sąlygos: Brave, aparatūros tvarkyklėms ir viskam, ką pridedate iš Store. „Windows“ programoms reikia jūsų pačių „Windows“ licencijos ir „Microsoft“ sąlygų.</translation>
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
            <translation>Paštas ir Kalendorius</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Pastabos</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Jūsų sąranka</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>„Windows“ programos</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Žaidimai</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Programos</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Tikra „Windows“ kopija veikia nematomai. Jos programos rodomos pradžios meniu kaip ir visos kitos.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Pasirinkite, iš kur gaunate žaidimus. Wild OS įdiegs tai, ką pasirinksite, ir įjungs viską, ko reikia.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Ar norite naudoti „Windows“ programas?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Šiame kompiuteryje yra %1 GB atminties, o reikia 8 GB, todėl čia to įjungti negalima.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Ar norite žaisti žaidimus?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Paruošia šį kompiuterį „Steam“. Dauguma „Windows“ žaidimų čia veikia be „Windows“.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Leisti man pasirinkti</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Kurios naršyklės norite?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Kaip turėtų veikti Wild OS?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Visos galimybės</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Stiklo efektai, animacijos ir valdikliai, suderinti greitam veikimui. Geriausia turint 8 GB atminties ar daugiau.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Taupanti atmintį</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Mažiau procesų fone, o nenaudojama atmintis suglaudinama. Geriausia senesniems kompiuteriams.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Ar šis kompiuteris tam tinka?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Atmintis</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Šiame kompiuteryje yra %1 GB. Reikia 8 GB.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualizavimas</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Įjungtas.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Išjungtas šio kompiuterio programinėje aparatinėje įrangoje. Pirmiausia jį reikia įjungti, tai užtruks minutę.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>„Windows“ licencija</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Šis kompiuteris pateiktas su „Windows 11 Pro“, todėl naudojama jo paties licencija. Nieko pirkti nereikia.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Šis kompiuteris pateiktas su „Windows Home“. Nustatymo metu jūsų bus paprašyta „Windows 11 Pro“ produkto rakto.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Šis kompiuteris pateiktas su „Windows“ licencija, todėl ji ir naudojama. Jei ji skirta „Windows Home“, nustatymo metu jūsų bus paprašyta „Windows 11 Pro“ produkto rakto.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Jūsų pasirinkimai</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Atmintis, kurią gali naudoti „Windows“</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Tik kol atidaryta „Windows“ programa</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Kada nustatyti</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Maždaug 35 minutės fone. Tuo metu galite naudotis kompiuteriu</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Iškart po diegimo</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Pradėsiu vėliau</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Sutinku su Microsoft %1 licencijos sąlygomis</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Didžiausia parduotuvė. Dauguma joje esančių „Windows“ žaidimų čia veikia be jokių pakeitimų.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>„Epic Games“ ir GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Abi vienoje vietoje, per programą „Heroic“.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Paleista šiuolaikiniu būdu</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Paleista senuoju būdu</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Ši diegimo programa paleista UEFI režimu.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Saugusis įkrovimas</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Išjungta. Po diegimo Wild OS padės žingsnis po žingsnio ją įjungti.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Saugos lustas</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Šiame kompiuteryje yra TPM 2.0 lustas.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Šiems žaidimams reikia TPM 2.0 lusto, o šiame kompiuteryje jo nėra.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Ne</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Taip</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Dokumentai</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Skaičiuoklės</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Pateiktys</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>El. paštas, įvykiai, žmonės ir užduotys</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Greitos pastabos ir sąrašai</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Penki klausimai. Bet kurį atsakymą vėliau galima pakeisti Nustatymuose.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Išjunkite, ko nenorite. Viskas lieka Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Pavyzdžiui, Microsoft Office, naudojant tikrą „Windows“ kopiją fone. Užima 45 GB disko vietos ir reikia „Windows 11 Pro“ licencijos.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Ar norite Wild OS biuro programų?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Paštas ir Kalendorius bei Pastabos. Muzika, Vaizdo įrašai, PDF ir Capture įdiegiamos bet kuriuo atveju.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Viskas</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Nėra</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave yra įtaisyta ir blokuoja reklamas bei stebėjimo priemones.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 įdiegiama pirmą kartą prisijungus ir tampa numatytąja naršykle.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Šiame kompiuteryje licencijos nerasta. Nustatymo metu reikės įvesti „Windows 11 Pro“ raktą.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Skaityti „Microsoft“ sąlygas</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Internetiniai žaidimai su anti-cheat</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Kai kurie paleidžiami tik kompiuteryje, kuris gali įrodyti, kad į jį nebuvo neleistinai įsikišta. Ši parinktis jį jiems paruošia.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Ar šis kompiuteris tinka anti-cheat?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Anti-cheat niekada negali veikti legacy režimu. Pirmiausia iš naujo paleiskite diegimo programą UEFI režimu.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>32 bitų palaikymas, kurio reikia Steam ir daugeliui žaidimų, įjungiamas automatiškai.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Disko paruošimas</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Ruošiamas diskas</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Šifravimas</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Diskas užrakinamas jūsų slaptažodžiu</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Sistemos failai</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Kopijuojami sistemos failai</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Nustatymai</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Paleisties meniu</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Nustatomas paleisties meniu</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Šis žingsnis dar vykdomas. Kai kuriuose kompiuteriuose jis trunka kelias minutes.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Šis žingsnis dar vykdomas, kol kas praėjo %n minutė. Kai kuriuose kompiuteriuose jis trunka kelias minutes.</numerusform>
                <numerusform>Šis žingsnis dar vykdomas, kol kas praėjo %n minutės. Kai kuriuose kompiuteriuose jis trunka kelias minutes.</numerusform>
                <numerusform>Šis žingsnis dar vykdomas, kol kas praėjo %n minučių. Kai kuriuose kompiuteriuose jis trunka kelias minutes.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Diegiama Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Tai trunka apie 10 minučių. Galite palikti diegimą veikti ir grįžti vėliau.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Baigiama</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Skaičiuojamas likęs laikas</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Liko maždaug minutė</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Liko maždaug %n minutė</numerusform>
                <numerusform>Liko maždaug %n minutės</numerusform>
                <numerusform>Liko maždaug %n minučių</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Diegimo eiga</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Išjungta</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Atlikta</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Dabar</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Paskutinis</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Kitas</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Taikoma kalba, klaviatūra ir jūsų pasirinkimai</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Viskas prasideda čia</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Paspauskite „Windows“ klavišą ir rašykite. Pradžia randa programas, failus ir nustatymus šiame kompiuteryje, ir niekas, ką įvedate, jo nepalieka.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Įtaisytas paštas ir kalendorius</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Vieną kartą pridėkite savo el. pašto paskyras, ir laiškai, įvykiai bei žmonės bus vienoje vietoje.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Atidarykite turimus failus</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write ir Slides atidaro ir įrašo Excel, Word ir PowerPoint failus.</translation>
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
            <translation>Paruošta diegti</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, neužšifruota</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Vieta</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Kita sistema</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Bus ištrinta</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Nieko</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Viskas šiame diske</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Keisti</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Anti-cheat</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>„Windows“ programos</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 ir %2 iš 5 biuro programų</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Įtraukta</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Prisijungus</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, nustatoma fone</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Daugiau nieko nustatyti nereikia</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Tai paskutinis žingsnis, prieš kam nors pasikeičiant diske.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, be biuro programų</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 ir visos biuro programos</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, taupant atmintį</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, visos galimybės</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Šalia „Windows“, kuri sumažinama iki %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Šalia kitos sistemos, kuri sumažinama iki %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Vietoj: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Vietoj „Windows“</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Visas diskas</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Jūsų nustatyti skaidiniai</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, užšifruota</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Įskaitant „Windows“ ir visus jos failus bei programas.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Įskaitant kitą sistemą ir visus jos failus.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Kalba</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, klaviatūra %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Trunka apie 10 minučių. Neatjunkite kompiuterio nuo maitinimo.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Tikrinamas šis kompiuteris.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS negalima įdiegti šiame kompiuteryje</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Šis kompiuteris</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Kad Wild OS galėtų veikti šalia „Windows“, joje reikia pakeisti vieną dalyką. Diegiant vietoj „Windows“ nieko keisti nereikia.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Kad Wild OS galėtų veikti šalia „Windows“, joje reikia pakeisti du dalykus. Diegiant vietoj „Windows“ nereikia nė vieno iš jų.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Kad Wild OS galėtų veikti šalia „Windows“, joje reikia pakeisti tris dalykus. Diegiant vietoj „Windows“ nereikia nė vieno iš jų.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Vienam dalykui reikia jūsų dėmesio.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Viskas paruošta Wild OS.</translation>
        </message>
    </context>
</TS>
