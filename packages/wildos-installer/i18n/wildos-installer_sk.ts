<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="sk">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Zavrieť inštalátor?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Nič z toho, čo ste tu vybrali, sa neuloží a váš disk zostane taký, aký je.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Chyba</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Inštalácia zlyhala</translation>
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
            <translation>%1 je už na tomto disku nainštalovaný. Nová inštalácia ho nahradí, rovnako ako všetko ostatné na disku.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Nainštalovať zavádzač na:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Spúšťací oddiel:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Bez odkladacieho priestoru</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Nahradiť %1 systémom %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Nahradiť oddiel</translation>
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
            <translation>Odkladací súbor</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Toto úložné zariadenie už obsahuje operačný systém, ale tabuľka oddielov &lt;strong&gt;%1&lt;/strong&gt; sa líši od požadovanej &lt;strong&gt;%2&lt;/strong&gt;.
&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Časť tohto disku používa živá relácia, takže ho Wild OS nemôže zmeniť. Vyberte iný disk.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Tento disk patrí do poľa RAID, ktoré nebeží, takže ho Wild OS nemôže zmeniť. Vyberte iný disk.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>V tomto počítači sme našli %1, ale %2 vedľa neho nemôže uvoľniť miesto. Možno je málo voľného miesta alebo je disk uzamknutý nástrojom BitLocker.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>V tomto počítači sme našli ďalšie systémy, ale %1 vedľa nich nemôže uvoľniť miesto.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Kam sa má %1 nainštalovať?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>iný systém</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 a programy pre Windows potrebujú %2. Dajte %1 viac miesta alebo vypnite programy pre Windows v kroku „Vaše nastavenie“.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>Vymaže sa %1 a všetky súbory na ňom.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>Vymaže sa %1 a %2 súborov na ňom.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 dostane %2 pre seba a programy pre Windows a %3 pre vaše súbory.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 dostane %2 pre seba a %3 pre vaše súbory.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 dostane celý disk. %2 aj všetky súbory v tomto systéme sa vymažú.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 dostane celý disk. Ostatné systémy aj všetky súbory v nich sa vymažú.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 si ponechá %2 a dnes využíva %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 potrebuje %2. Dajte mu viac miesta.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Vyberte oddiely a na čo má každý slúžiť. Pre skúsených používateľov.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Najprv si skopírujte všetko, čo si chcete nechať.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Všetko na disku sa vymaže, teda aj %1, ktorý na ňom už je, a vaše súbory.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Všetko na disku sa vymaže.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Všetko na tomto disku sa vymaže, teda aj %1 a všetky súbory a programy na ňom. Najprv si skopírujte všetko, čo si chcete nechať.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Všetko na tomto disku sa vymaže, teda aj %1 a %2 súborov a programov na ňom. Najprv si skopírujte všetko, čo si chcete nechať.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Všetko na tomto disku sa vymaže.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Všetko na tomto disku sa vymaže. Najprv si skopírujte všetko, čo si chcete nechať.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Každému polovicu</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Koľko miesta má dostať %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Práve sa používa. Vysuňte ho v Súboroch a spustite inštalátor znova.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Je súčasťou väčšieho zväzku.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Ponechať %1 a pridať %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Ponechať ostatné systémy a pridať %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Nedostupné, kým Windows nebude mať 40 GB voľného miesta. Pozrite si krok „Tento počítač“.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Nedostupné, kým sa nezmenia nastavenia Windows uvedené v kroku „Tento počítač“.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Nič iné na tomto disku sa nevymaže.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Nič sa nevymaže.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Odporúčané, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastaviť disky ručne</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Najmenej, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Systémy na tomto disku sa z neho spúšťajú.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Tieto sa nedajú nahradiť</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Tento počítač má jeden disk s veľkosťou %1, na ktorom je %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Tento počítač má jeden disk s veľkosťou %1, na ktorom nie je iný systém.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Tento počítač má jeden disk s veľkosťou %1, na ktorom sú iné systémy.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Toto je disk s veľkosťou %1, na ktorom je %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Toto je disk s veľkosťou %1, na ktorom nie je iný systém.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Toto je disk s veľkosťou %1, na ktorom sú iné systémy.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Na tomto staršom type disku (MBR) nie je miesto pre ďalšie oddiely, ktoré %1 potrebuje.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Príliš malý. %1 potrebuje %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Použiť celý disk</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Ktorý oddiel má %1 nahradiť?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Oddiel vyberiete vy. Vymaže sa, %1 príde na jeho miesto a ostatné zostanú.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Pri každom spustení počítača si vyberiete, ktorý systém použiť. Nič sa nevymaže.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Tento počítač nespĺňa minimálne požiadavky na inštaláciu %1.&lt;br/&gt;Inštalácia nemôže pokračovať.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Inštalátor zlyhal pri vytváraní oddielu na disku „%1“.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Inštalátor zlyhal pri vytváraní tabuľky oddielov na zariadení %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Inštalátor zlyhal pri odstraňovaní oddielu %1.</translation>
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
            <translation>&lt;b&gt;Nie je miesto na spúšťací oddiel.&lt;/b&gt; Tento disk už má štyri primárne oddiely. Jeden odstráňte alebo použite oddiel vnútri jeho rozšíreného oddielu.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Vymaže sa: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Pridať oddiel</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>Spúšťacia oblasť BIOS</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Vyberte, na čo má slúžiť</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Odstrániť</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Nepoužívať</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>Spúšťacie súbory EFI</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>Systém EFI</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Šifrovať</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Vymazať a naformátovať</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Vytvorí sa spolu so systémovým oddielom Wild OS na tomto počítači s BIOSom. Spúšťací program tu má uloženú svoju časť.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Vytvorí sa spolu so systémovým oddielom Wild OS. Obsahuje to, čo počítač potrebuje pred zadaním hesla disku, takže sa nikdy nešifruje.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Potrebné pre nový oddiel</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Nový oddiel</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Iný oddiel (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastaviť disky ručne</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Zdieľaný s Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Veľkosť</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Odkladací priestor</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Vrátiť všetky zmeny</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Používa rovnaké heslo ako systém</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Spúšťacie súbory Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Systém Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Vytvorí sa %n nový oddiel.</numerusform>
                <numerusform>Vytvoria sa %n nové oddiely.</numerusform>
                <numerusform>Vytvorí sa %n nových oddielov.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Odtiaľto sa spúšťa Windows aj Wild OS. Wild OS pridá vlastnú položku spustenia a nič iné nezmení.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows a jeho súbory zostanú také, aké sú.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Údaje Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Obnovenie Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Vyhradené pre Windows</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Spúšťacie súbory Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Vymaže obsah a začne nanovo</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Vaše súbory (domovský priečinok)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>na spúšťanie z GPT na počítačoch s BIOSom</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>pripojený v %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>žiadny systém súborov, ktorý Wild OS pozná</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>zatiaľ nenaformátovaný</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>používa sa, keď je pamäť plná</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>používa sa, keď je pamäť plná, šifrovaný</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Využité: %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Vyberte, na čo má slúžiť každá časť disku.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Vyberte, na čo má slúžiť nový oddiel.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Voľné miesto</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Ponechať bez zmeny</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Nový</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Vyberte jednu časť disku pre systém Wild OS.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Veľkosť v GB</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Použitie: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS potrebuje pre svoj systém %1. Bude to fungovať, ale miesto sa môže zaplniť.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Nič sa nevymaže a vytvorí sa %n nový oddiel.</numerusform>
                <numerusform>Nič sa nevymaže a vytvoria sa %n nové oddiely.</numerusform>
                <numerusform>Nič sa nevymaže a vytvorí sa %n nových oddielov.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Nič sa nevymaže.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows a jeho súbory. Ak chcete vedľa neho uvoľniť miesto, vráťte sa a vyberte „Ponechať Windows a pridať Wild OS“, alebo oddiel odstráňte tu a tým ho vymažte.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Inštalátor zlyhal pri formátovaní oddielu %1 na disku „%2“.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Inštalátor nie je spustený s právami správcu.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Počítač neobsahuje dostatok operačnej pamäte. Vyžaduje sa aspoň %1 GiB.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Nie je dostatok miesta na disku. Vyžaduje sa aspoň %1 GiB.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Pomoc s inštaláciou</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Inštalácia trvá asi 10 minút. Na disku sa nič nezmení, kým v poslednom kroku nestlačíte „Inštalovať“, takže sa môžete najprv poobzerať.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Jazyk a klávesnica</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Vyberte rozloženie, ktoré je natlačené na klávesoch, a vyskúšajte ho v poli. Záleží na ňom pri hesle disku, ktoré zadávate skôr, než sa načíta čokoľvek iné.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tento počítač</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Skontroluje tento počítač. Oranžová značka je nastavenie, ktoré treba zmeniť vo Windows, aby vedľa neho mohol byť Wild OS. Na nahradenie Windows netreba žiadne z nich.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavenie</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Niekoľko otázok o tom, ako budete tento počítač používať. Čokoľvek preskočíte, môžete nastaviť neskôr v Nastaveniach.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Kam inštalovať</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Ponechajte Windows a rozdeľte disk, nahraďte ho alebo si nastavte oddiely sami.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Heslo disku</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Keď je počítač vypnutý, všetko zamkne. Obnovovací kľúč je náhradný prístup pre prípad, že heslo zabudnete.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Po inštalácii</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Po reštarte počítača sa Wild OS opýta na región, Wi-Fi a účet a môže preniesť vaše súbory z Windows.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Ktorá možnosť je pre mňa tá pravá?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Ponechať Windows a pridať Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Najlepšie, ak Windows ešte občas potrebujete. Oba systémy zostanú na disku a pri každom zapnutí si vyberiete, ktorý sa spustí. Windows si ponechá svoje súbory a miesto, ktoré dáte systému Wild OS, sa vezme z voľného miesta Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Nahradiť Windows systémom Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Najlepšie, ak už Windows nepotrebujete. Všetko na disku sa vymaže, takže si najprv skopírujte súbory na disk USB alebo do online úložiska. Wild OS dostane celý disk.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Nahradiť oddiel</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Najlepšie, ak ste už pre Wild OS oddiel vytvorili alebo ho chcete namiesto iného systému. Vyberiete jeden oddiel a vymaže sa len ten. Všetko, čo Wild OS potrebuje, sa zmestí doň.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Nastaviť disky ručne</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Pre tých, ktorí sa v oddieloch vyznajú: určite, na čo každá časť disku slúži, aká je veľká a či je šifrovaná.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Zapnutie virtualizácie</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Programy pre Windows bežia v kópii Windows, ktorá potrebuje virtualizáciu procesora. Je to nastavenie vo firmvéri počítača, teda v ponuke, ktorá je k dispozícii skôr, než sa čokoľvek spustí. Jej zapnutím sa nič iné nezmení.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Ako sa volá</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V alebo SVM Mode. Zvyčajne je v časti Advanced, CPU Configuration alebo Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Reštartujte počítač. Pri spúšťaní stlačte kláves, ktorý počítač ukáže pre Setup alebo BIOS: často F2, Delete, F10 alebo Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Nájdite nastavenie virtualizácie a prepnite ho na Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Uložte zmeny a odíďte, zvyčajne klávesom F10, a znova spustite tento inštalátor.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Spustenie inštalátora v režime UEFI</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Tento inštalátor bol spustený po starom, v režime legacy BIOS. Wild OS sa tak nainštaluje bez problémov, ale hry s anti-cheatom potrebujú počítač spustený moderným spôsobom, cez UEFI, so zapnutým Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Reštartujte počítač s vloženým USB kľúčom. Pri spúšťaní stlačte kláves pre ponuku spustenia: často F12, F11, F8 alebo Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Vyberte položku USB kľúča, ktorá sa začína na UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Ak tam žiadna položka UEFI nie je, otvorte nastavenia firmvéru (často F2 alebo Delete), vypnite CSM alebo podporu Legacy, uložte zmeny a skúste to znova.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Pozastavenie nástroja BitLocker vo Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker je vlastné šifrovanie jednotiek systému Windows. Kým je zapnutý, nič mimo Windows nemôže bezpečne zmenšiť jednotku s Windows, a práve tak Wild OS získava miesto. Pozastavenie trvá do najbližšieho reštartu Windows, potom ho Windows sám znova zapne.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Skôr než začnete</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Uistite sa, že poznáte heslo svojho konta Microsoft alebo máte kľúč na obnovenie nástroja BitLocker. Windows ich môže vyžadovať.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Reštartujte počítač a spustite Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Otvorte Nastavenia, potom „Ochrana osobných údajov a zabezpečenie“ a „Šifrovanie zariadenia“. V niektorých vydaniach namiesto toho v ponuke Štart vyhľadajte „Spravovať BitLocker“.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Vyberte „Pozastaviť ochranu“ (alebo vypnite „Šifrovanie zariadenia“) a potvrďte.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Z Windows reštartujte rovno späť do tohto inštalátora a stlačte „Skontrolovať znova“.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Vypnutie rýchleho spustenia vo Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Rýchle spustenie je nastavenie Windows. Pri vypnutí sa Windows v skutočnosti neukončí: uloží svoj stav na disk a jednotku s Windows nechá označenú ako používanú. Zmeny tejto jednotky z iného systému potom môžu spôsobiť stratu alebo poškodenie súborov. S vypnutým rýchlym spustením sa Windows spúšťa o pár sekúnd pomalšie a vypína sa správne.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Spustite Windows a otvorte Ovládací panel, potom „Hardvér a zvuk“ a „Možnosti napájania“.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Vľavo vyberte „Vybrať akcie pre tlačidlá napájania“.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Vyberte „Zmeniť nastavenia, ktoré momentálne nie sú k dispozícii“.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Zrušte začiarknutie „Zapnúť rýchle spustenie“ a stlačte „Uložiť zmeny“.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Vypnite Windows, znova spustite tento inštalátor a stlačte „Skontrolovať znova“.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Úplné vypnutie Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows naposledy nedokončil vypínanie, takže je jeho jednotka označená ako stále používaná. Správnym vypnutím sa to vyrieši.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Spustite Windows a prihláste sa.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Podržte kláves Shift a v ponuke Štart vyberte „Vypnúť“.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Znova spustite tento inštalátor a stlačte „Skontrolovať znova“.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Uvoľnenie miesta vo Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS potrebuje 40 GB, ktoré sa vezmú z voľného miesta na jednotke s Windows. Windows si ponechá to, čo už využíva.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Spustite Windows a otvorte Nastavenia, potom „Systém“ a „Ukladací priestor“.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Použite „Odporúčania na vyčistenie“, vyprázdnite Kôš a presuňte veľké súbory, napríklad videá, na inú jednotku.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Keď bude voľných aspoň 45 GB, znova spustite tento inštalátor a stlačte „Skontrolovať znova“.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>O hesle disku</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS šifruje svoju časť disku. Bez hesla disku alebo obnovovacieho kľúča je jej obsah nečitateľný, a to aj pre niekoho, kto disk vyberie.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Obnovovací kľúč</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Druhý spôsob, ako odomknúť disk. Na konci inštalácie ho uložte na USB kľúč alebo si ho zapíšte a uchovávajte ho mimo tohto počítača.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Bez šifrovania</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Spúšťa sa o niečo rýchlejšie, ale každý, kto má váš počítač, môže čítať vaše súbory.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Denník inštalátora</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Zavrieť</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>Disk USB</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Tento disk sa nepodarilo otvoriť. Skúste iný.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Obnovovací kľúč Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Tento kľúč odomkne disk počítača, na ktorý ste nainštalovali Wild OS, ak sa niekedy zabudne heslo disku. Uchovávajte ho inde než pri tom počítači.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Kľúč sa na tento disk nepodarilo zapísať. Skúste iný.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Uložiť kópiu licencie</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Textové súbory (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Súbor s licenciou sa nepodarilo prečítať.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Licenciu sa tam nepodarilo uložiť. Skúste iný priečinok alebo jednotku.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>Všeobecná verejná licencia GNU</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>Všeobecná verejná licencia GNU, verzia 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Verzia 3, 29. júna 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Úplný, nezmenený text. Iba v angličtine.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>V tomto systéme chýba súbor s licenciou. Všeobecnú verejnú licenciu GNU nájdete na gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Záruky a zodpovednosti sa týkajú oddiely 15 a 16. Kópia sa nainštaluje s Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Uložiť kópiu</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Zavrieť</translation>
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
            <translation>Miesto ponechané pre %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Zhromažďujú sa informácie o systéme…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Žiadny z nových oddielov sa nedá zašifrovať. Vráťte sa a vypnite šifrovanie alebo vytvorte nový systémový oddiel Wild OS.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Nie je tu žiadny disk, na ktorý by sa dal Wild OS nainštalovať.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Chýba heslo disku, ktorým by sa disk uzamkol.</translation>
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
Žiadny výstup z príkazu.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Nesprávne parametre pre volanie úlohy procesu.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Príkaz &lt;i&gt;%1&lt;/i&gt; nečakane skončil.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Zlyhalo dokončenie príkazu &lt;i&gt;%1&lt;/i&gt; počas doby %2 sekúnd.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Zlyhalo spustenie príkazu &lt;i&gt;%1&lt;/i&gt; .</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Príkaz &lt;i&gt;%1&lt;/i&gt; skončil s ukončovacím kódom %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Externý príkaz nečakane skončil.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Zlyhalo dokončenie externého príkazu.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Zlyhalo spustenie externého príkazu.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Externý príkaz bol dokončený s chybami.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Počas spúšťania príkazu sa vyskytla interná chyba.</translation>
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
            <translation>Inštalátor zlyhal pri zmene veľkosti oddielu %1 na disku „%2“.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Inštalátor zlyhal pri nastavovaní príznakov na oddieli %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Ukázať, ako na to</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>V tomto počítači sa zatiaľ nič nezmenilo.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Zatiaľ sa nič nezmenilo.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Kontroluje sa</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Skontrolovať znova</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Späť</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Inštalovať</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Pokračovať</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Reštartovať teraz</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Zavrieť inštalátor</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Windows môžete nahradiť aj bez zmeny týchto nastavení.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Prijmite podmienky spoločnosti Microsoft a Windows sa nastaví hneď po inštalácii.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Neskôr to nájdete v Nastaveniach v časti Aplikácie pre Windows.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Neskôr to nájdete v Nastaveniach v časti Hry.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Neskôr ich nájdete v Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Až do posledného kroku sa na disku nič nezmení.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Účet si vytvoríte po reštarte.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Môžete to nechať bežať a vrátiť sa neskôr.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Ak chcete pokračovať, uložte si kľúč alebo si ho odpíšte.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Začať odznova</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Ak chcete pokračovať, vytvorte nový USB kľúč.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Kam inštalovať</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Inštalácia</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Inštalovať Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Pomoc s výberom</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Získať pomoc</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Informácie o ladení</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Zavrieť inštalátor</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavenie</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pre Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Hry</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Aplikácie</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Otázky</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Jazyk a klávesnica</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Podmienky</translation>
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
            <translation>Windows používa BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Rýchle spustenie Windows je zapnuté</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Zabezpečené spustenie je zapnuté</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Napájanie z batérie</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Pred inštaláciou pripojte počítač k napájaniu. Ak sa batéria v polovici vybije, Wild OS sa nespustí.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Pripojené k napájaniu</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows sa úplne nevypol</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Dostatok miesta</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Na disku Windows (C:) je voľných %1 GB. Wild OS potrebuje 40 GB.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Zabezpečené spustenie je vypnuté</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS funguje v oboch prípadoch. Nemusíte to meniť.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS sa nainštaluje aj takto. Nič netreba meniť.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Disk Windows (C:) je takmer plný</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows má %1 GB voľného miesta. Wild OS z neho potrebuje 40 GB, aby mohol byť vedľa Windows.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Na vašom disku s veľkosťou %1 GB je miesto. Wild OS potrebuje 40 GB.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Nedostatok miesta</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS potrebuje disk s veľkosťou aspoň 40 GB. Najväčší tu má %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Vlastné šifrovanie diskov systému Windows. Pozastavte ho vo Windows, aby sa dal jeho disk zmenšiť.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Necháva Windows v polospánku, čo môže poškodiť súbory otvorené z iného systému.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS s ním funguje, takže ho nechajte zapnuté.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Nechajte počítač pripojený k napájaniu, kým sa inštalácia neskončí.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Jeho disk je stále označený ako používaný, takže sa zatiaľ nedá zmenšiť. Najprv Windows riadne vypnite.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tento počítač sa spúšťa v režime legacy BIOS</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tento USB kľúč je poškodený</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Niektoré súbory na ňom sa nedajú prečítať, takže by inštalácia zlyhala. Stiahnite Wild OS znova a vytvorte nový kľúč.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Chráňte svoje súbory</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Heslo disku</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Príliš krátke</translation>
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
            <translation>Priemerné</translation>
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
            <translation>Zadajte ho znova</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Heslá sa zhodujú</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Heslá sa zatiaľ nezhodujú</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Vytvoriť obnovovací kľúč</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS zamkne svoju časť disku heslom, ktoré zadáte pri každom spustení počítača.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Zašifrovať tento disk</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Odporúča sa. Bez hesla nikto neprečíta, čo na ňom je.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Ktokoľvek, kto má tento počítač alebo z neho vyberie disk, môže čítať vaše súbory.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Použite aspoň 8 znakov.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Náhradný prístup, ak zabudnete heslo. Na konci si ho uložíte alebo odpíšete.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Ak stratíte heslo aj obnovovací kľúč, nikto vaše súbory nezíska späť, ani my.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Ak stratíte heslo, nikto vaše súbory nezíska späť, ani my.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Šifrovanie sa nedá zapnúť neskôr bez novej inštalácie.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS je nainštalovaný</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Váš obnovovací kľúč</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Uložiť na USB kľúč</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Mám ho zapísaný</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Hľadať znova</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Obnovovací kľúč sa nepodarilo pridať, takže disk odomkne iba heslo disku.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Inštalácia sa nedokončila</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Ešte jedna vec pred reštartom. Uložte si tento kľúč inam než do tohto počítača.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Teraz reštartujte počítač. Potom si vytvoríte účet a pripojíte sa k Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Vyberte USB kľúč a reštartujte počítač. Potom si vytvoríte účet, pripojíte sa k Wi-Fi a prenesiete svoje súbory.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Vyberte USB kľúč a reštartujte počítač. Potom si vytvoríte účet a pripojíte sa k Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Odomkne disk, ak zabudnete heslo. Zobrazuje sa iba teraz a už nikdy znova.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, pripojené</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Uložiť sem</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>Nenašiel sa žiadny USB kľúč</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Pripojte iný USB kľúč než ten s Wild OS a stlačte „Hľadať znova“.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Obnovovací kľúč máte odpísaný.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Obnovovací kľúč bol uložený na USB kľúč.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Pri spustení počítača si v ponuke vyberiete Wild OS alebo Windows.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Pri spustení počítača si v ponuke vyberiete Wild OS alebo druhý systém.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Inštalácia sa zastavila pri príprave disku. Do ponuky spúšťania sa nič nepridalo.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Inštalácia sa zastavila pri zamykaní disku vaším heslom. Do ponuky spúšťania sa nič nepridalo.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Inštalácia sa zastavila pri kopírovaní systémových súborov. Do ponuky spúšťania sa nič nepridalo.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Inštalácia sa zastavila pri použití vašich volieb. Do ponuky spúšťania sa nič nepridalo.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Inštalácia sa zastavila pri nastavovaní ponuky spúšťania.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Čo sa pokazilo</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Čo skúsiť</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Použite iný port USB alebo pripravte USB kľúč znova na inom počítači a začnite odznova.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Začnite odznova. Ak sa inštalácia zastaví na rovnakom mieste, požiadajte o pomoc na wildos.io a pošlite denník.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Úplné podrobnosti</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Uložené ako installation.log v domovskom priečinku tejto relácie.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Denník krok za krokom opisuje, čo inštalátor urobil.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Otvoriť denník</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Licencia nebola prijatá</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS sa nainštaluje až po začiarknutí políčka na prvej stránke. V tomto počítači sa nič nezmenilo.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Obnovovací kľúč sa nepodarilo pridať</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Inštalátor stratil heslo disku alebo obnovovací kľúč skôr, než mohol kľúč pridať.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Inštalátor nenašiel žiadny šifrovaný oddiel, ku ktorému by ho pridal.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>Program cryptsetup ho nemohol pridať k {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Inštalovať Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Inštalátor systému</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Inštalovať Wild OS do tohto počítača</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>inštalovať;inštalátor;inštalácia;calamares;nastavenie;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Hľadať rozloženia</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Výrazu „%1“ nezodpovedá žiadne rozloženie</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Vyberte jazyk a klávesnicu</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS ich používa odteraz aj po inštalácii.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Jazyk</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Hľadať jazyky</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Výrazu „%1“ nezodpovedá žiadny jazyk</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Klávesnica</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Vyskúšajte klávesy</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Napíšte pár písmen a symbolov, napríklad %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Heslo disku sa zadáva na tejto klávesnici, preto vyskúšajte symboly, ktoré v ňom používate.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Slobodný softvér, bez záruky</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Môžete ho používať, kopírovať, meniť a zdieľať</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Dodáva sa taký, aký je, bez záruky</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Nikto nesľubuje, že Wild OS bude na tomto počítači fungovať, hodiť sa na konkrétnu úlohu alebo byť bez chýb.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Ľudia, ktorí ho tvoria, nenesú zodpovednosť</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Skôr než budete pokračovať, zálohujte</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Inštalácia zmení váš disk. Všetko, o čo nemôžete prísť, najprv skopírujte na bezpečné miesto.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Prečítať celú licenciu</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS je zadarmo a má otvorený zdrojový kód. Skôr než ho nainštalujete, prečítajte si, čo to znamená.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Vydané pod licenciou GNU General Public License, verzia 3 alebo novšia. Bez poplatkov a bez účtu.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Ak sa stratia súbory alebo práca alebo sa počítač nespustí, projekt a jeho prispievatelia nenesú zodpovednosť v rozsahu, v akom to zákon dovoľuje.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Beriem na vedomie, že Wild OS je bez záruky a že ho inštalujem na vlastné riziko.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Ostatný softvér má vlastné podmienky: Brave, ovládače hardvéru a všetko, čo pridáte zo Store. Programy pre Windows vyžadujú vašu vlastnú licenciu Windows a podmienky spoločnosti Microsoft.</translation>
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
            <translation>Pošta a Kalendár</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Poznámky</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Vaše nastavenie</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pre Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Hry</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Aplikácie</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Skutočná kópia Windows beží skryto na pozadí. Jej programy sa objavia v ponuke Štart ako každá iná aplikácia.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Vyberte, odkiaľ máte svoje hry. Wild OS tieto obchody nainštaluje a zapne to, čo potrebujú.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Chcete spúšťať programy pre Windows?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Tento počítač má %1 GB pamäte a treba 8 GB, takže sa to tu nedá zapnúť.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Chcete hrať hry?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Pripraví tento počítač na Steam. Väčšina hier pre Windows tu beží bez Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Chcem si vybrať</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Ktorý prehliadač chcete?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Ako má Wild OS bežať?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Plný zážitok</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Sklo, animácie a miniaplikácie, vyladené na rýchlosť. Najlepšie s 8 GB pamäte alebo viac.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Úspora pamäte</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Menej procesov na pozadí a kompresia nevyužívanej pamäte. Najlepšie pre staršie počítače.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Zvládne to tento počítač?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Pamäť</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Tento počítač má %1 GB. Treba 8 GB.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualizácia</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Zapnutá.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Vypnutá vo firmvéri tohto počítača. Najprv ju treba zapnúť, zaberie to minútku.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Licencia Windows</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Tento počítač bol dodaný s Windows 11 Pro, takže sa použije jeho vlastná licencia. Nič netreba kupovať.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tento počítač bol dodaný s Windows Home. Počas nastavovania vás požiadame o kľúč Windows 11 Pro.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tento počítač bol dodaný s licenciou Windows, takže sa použije. Ak je pre Windows Home, počas nastavovania vás požiadame o kľúč Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Vaše voľby</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Pamäť, ktorú smie Windows použiť</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Len keď je otvorený program pre Windows</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Kedy to nastaviť</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Asi 35 minút na pozadí. Počítač môžete zatiaľ používať</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Hneď po inštalácii</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Spustím to neskôr</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Súhlasím s licenčnými podmienkami Microsoftu pre %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Najväčší obchod. Väčšina jeho hier pre Windows tu beží bez akýchkoľvek úprav.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games a GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Oboje na jednom mieste, v aplikácii Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Spustené moderným spôsobom</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Spustené po starom</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Tento inštalátor bol spustený v režime UEFI.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Zabezpečené spustenie</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Vypnuté. Zapnutím vás Wild OS prevedie po inštalácii.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Bezpečnostný čip</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Tento počítač má čip TPM 2.0.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Tieto hry potrebujú čip TPM 2.0 a tento počítač ho nemá.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Nie</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Áno</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Dokumenty</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Tabuľky</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Prezentácie</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>E-maily, udalosti, ľudia a úlohy</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Rýchle poznámky a zoznamy</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Päť otázok. Každú odpoveď môžete neskôr zmeniť v Nastaveniach.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Vypnite, čo nechcete. Všetko zostane k dispozícii v Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Napríklad Microsoft Office, pomocou skutočnej kópie Windows na pozadí. Zaberie 45 GB na disku a vyžaduje licenciu Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Chcete kancelárske aplikácie Wild OS?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Pošta a Kalendár a Poznámky. Hudba, Videá, PDF a Capture sa nainštalujú v každom prípade.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Všetko</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Žiadne</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave je súčasťou systému a blokuje reklamy a sledovacie prvky.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 sa nainštaluje pri prvom prihlásení a stane sa predvoleným prehliadačom.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>V tomto počítači sa žiadna nenašla. Pri nastavovaní sa zobrazí výzva na zadanie kľúča Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Prečítať podmienky spoločnosti Microsoft</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Online hry s anti-cheatom</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Niektoré sa spustia iba na počítači, ktorý dokáže preukázať, že doň nikto nezasahoval. Táto voľba ho na ne pripraví.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Zvládne tento počítač anti-cheat?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>V režime legacy nemôže anti-cheat nikdy fungovať. Najprv spustite inštalátor znova v režime UEFI.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>32-bitová podpora, ktorú potrebuje Steam a mnoho hier, sa zapne za vás.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Príprava disku</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Pripravuje sa disk</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Šifrovanie</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Disk sa uzamyká vaším heslom</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Systémové súbory</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Kopírujú sa systémové súbory</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Nastavenia</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Ponuka spúšťania</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Nastavuje sa ponuka spúšťania</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Na tomto kroku sa stále pracuje. Na niektorých počítačoch trvá pár minút.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Na tomto kroku sa stále pracuje, zatiaľ %n minútu. Na niektorých počítačoch trvá pár minút.</numerusform>
                <numerusform>Na tomto kroku sa stále pracuje, zatiaľ %n minúty. Na niektorých počítačoch trvá pár minút.</numerusform>
                <numerusform>Na tomto kroku sa stále pracuje, zatiaľ %n minút. Na niektorých počítačoch trvá pár minút.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Inštaluje sa Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Trvá to asi 10 minút. Môžete počítač nechať pracovať a vrátiť sa neskôr.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Dokončuje sa</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Počíta sa zostávajúci čas</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Zostáva asi minúta</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Zostáva asi %n minúta</numerusform>
                <numerusform>Zostávajú asi %n minúty</numerusform>
                <numerusform>Zostáva asi %n minút</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Priebeh inštalácie</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Vypnuté</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Hotovo</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Teraz</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Nakoniec</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Ďalej</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Používa sa váš jazyk, klávesnica a voľby</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Všetko sa začína tu</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Stlačte kláves Windows a píšte. Ponuka Štart nájde aplikácie, súbory a nastavenia v tomto počítači a nič z toho, čo napíšete, ho neopustí.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Vstavaná pošta a kalendár</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Pridajte svoje e-mailové účty raz a správy, udalosti a ľudí budete mať pohromade.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Otvorte súbory, ktoré už máte</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write a Slides otvárajú a ukladajú súbory aplikácií Excel, Word a PowerPoint.</translation>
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
            <translation>Pripravené na inštaláciu</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, nešifrované</translation>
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
            <translation>Vymaže sa</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Nič</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Všetko na tomto disku</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Zmeniť</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Anti-cheat</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Programy pre Windows</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 a kancelárske aplikácie (%2 z 5)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Obsahuje</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Po prihlásení</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, nastaví sa na pozadí</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Nič ďalšie netreba nastaviť</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Toto je posledný krok, než sa na disku čokoľvek zmení.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, bez kancelárskych aplikácií</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 a všetky kancelárske aplikácie</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, úspora pamäte</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, plný zážitok</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Vedľa Windows, ktorý sa zmenší na %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Vedľa druhého systému, ktorý sa zmenší na %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Namiesto: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Namiesto Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Celý disk</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Oddiely, ktoré ste nastavili</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, šifrovaný</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Vrátane Windows a všetkých jeho súborov a programov.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Vrátane druhého systému a všetkých jeho súborov.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Jazyk</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, klávesnica %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Trvá asi 10 minút. Nechajte počítač pripojený k napájaniu.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Kontroluje sa tento počítač.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS sa nedá nainštalovať na tento počítač</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tento počítač</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Aby vedľa Windows mohol byť Wild OS, treba v ňom zmeniť jednu vec. Na nahradenie Windows netreba meniť nič.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Aby vedľa Windows mohol byť Wild OS, treba v ňom zmeniť dve veci. Na nahradenie Windows netreba ani jednu.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Aby vedľa Windows mohol byť Wild OS, treba v ňom zmeniť tri veci. Na nahradenie Windows netreba žiadnu z nich.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Jedna vec vyžaduje vašu pozornosť.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Všetko je pripravené na Wild OS.</translation>
        </message>
    </context>
</TS>
