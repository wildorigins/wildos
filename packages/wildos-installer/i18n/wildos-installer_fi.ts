<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fi">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Suljetaanko asennusohjelma?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Mitään täällä tehtyjä valintoja ei säilytetä, ja levysi pysyy ennallaan.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Virhe</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Asennus epäonnistui</translation>
        </message>
    </context>
    <context>
        <name>ChoicePage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>%1 is already installed on this disk. Installing it again replaces it, and everything else on the disk.</source>
            <translation>%1 on jo asennettu tälle levylle. Uudelleenasennus korvaa sen ja kaiken muun levyllä.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Asenna käynnistyslatain levylle:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Käynnistysosio:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Ei sivutusta</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Korvaa %1 järjestelmällä %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Korvaa osio</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Levy</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Sivutustiedosto</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Kiintolevyllä on jo käyttöjärjestelmä, mutta osiotaulu &lt;strong&gt;%1&lt;/strong&gt; on erilainen kuin tarvitaan &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Osa tästä levystä on live-istunnon käytössä, joten Wild OS ei voi muuttaa sitä. Valitse toinen levy.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Tämä levy kuuluu RAID-joukkoon, joka ei ole käynnissä, joten Wild OS ei voi muuttaa sitä. Valitse toinen levy.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Tästä tietokoneesta löytyi %1, mutta %2 ei voi tehdä tilaa sen rinnalle. Vapaata tilaa voi olla liian vähän, tai se voi olla lukittu BitLockerilla.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Tästä tietokoneesta löytyi muita järjestelmiä, mutta %1 ei voi tehdä tilaa niiden rinnalle.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Minne %1 asennetaan?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>toinen järjestelmä</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 ja Windows-ohjelmat tarvitsevat tilaa %2. Anna järjestelmälle %1 enemmän tilaa tai poista Windows-ohjelmat käytöstä Käyttöönotto-vaiheessa.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 ja kaikki sen tiedostot poistetaan.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 ja sen tiedostot (%2) poistetaan.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 saa %2 itselleen ja Windows-ohjelmille sekä %3 tiedostoillesi.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 saa %2 itselleen ja %3 tiedostoillesi.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 saa koko levyn. %2 ja kaikki sen tiedostot poistetaan.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 saa koko levyn. Muut järjestelmät ja kaikki niiden tiedostot poistetaan.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 säilyttää %2 ja käyttää nyt %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 tarvitsee %2. Anna sille enemmän tilaa.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Valitse osiot ja niiden käyttötarkoitukset. Kokeneille käyttäjille.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Kopioi ensin talteen kaikki, minkä haluat säilyttää.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Kaikki levyllä oleva poistetaan, mukaan lukien sillä jo oleva %1 ja tiedostosi.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Kaikki levyllä oleva poistetaan.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Kaikki tällä levyllä oleva poistetaan, mukaan lukien %1 ja kaikki sen tiedostot ja ohjelmat. Kopioi ensin talteen kaikki, minkä haluat säilyttää.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Kaikki tällä levyllä oleva poistetaan, mukaan lukien %1 ja sen tiedostot ja ohjelmat (%2). Kopioi ensin talteen kaikki, minkä haluat säilyttää.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Kaikki tällä levyllä oleva poistetaan.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Kaikki tällä levyllä oleva poistetaan. Kopioi ensin talteen kaikki, minkä haluat säilyttää.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Puolet kummallekin</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Kuinka paljon tilaa %1 saa?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Käytössä juuri nyt. Poista se käytöstä Tiedostoissa ja käynnistä asennusohjelma uudelleen.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Se on osa suurempaa taltiota.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Säilytä %1 ja lisää %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Säilytä muut järjestelmät ja lisää %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Ei käytettävissä, ennen kuin Windowsissa on 40 Gt vapaata tilaa. Katso Tämä tietokone.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Ei käytettävissä, ennen kuin Tämä tietokone -vaiheen Windows-asetukset on muutettu.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Mitään muuta tältä levyltä ei poisteta.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Mitään ei poisteta.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Suositus, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Määritä levyt itse</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Pienin, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Tämän levyn järjestelmät käynnistyvät siitä.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Näitä ei voi korvata</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Tässä tietokoneessa on yksi levy (%1), jolla on %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Tässä tietokoneessa on yksi levy (%1), jolla ei ole muuta järjestelmää.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Tässä tietokoneessa on yksi levy (%1), jolla on muita järjestelmiä.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Tämän levyn koko on %1, ja sillä on %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Tämän levyn koko on %1, eikä sillä ole muuta järjestelmää.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Tämän levyn koko on %1, ja sillä on muita järjestelmiä.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Tällä vanhemman tyyppisellä levyllä (MBR) ei ole tilaa lisäosioille, jotka %1 tarvitsee.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Liian pieni. %1 tarvitsee %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Käytä koko levy</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Minkä osion %1 korvaa?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Sinä valitset osion. Se tyhjennetään, %1 tulee sen tilalle ja muut jäävät.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Valitset käytettävän järjestelmän aina, kun tietokone käynnistyy. Mitään ei poisteta.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Tämä tietokone ei täytä vähimmäisvaatimuksia, jotta %1 voitaisiin asentaa.&lt;br/&gt;Asennusta ei voi jatkaa.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Asennusohjelma ei voinut luoda osiota levylle ”%1”.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Asennusohjelma ei voinut luoda osiotaulua kohteeseen %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Asennusohjelma ei voinut poistaa osiota %1.</translation>
        </message>
    </context>
    <context>
        <name>DiskEditorPage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>%1 MB</source>
            <extracomment>A size. MB as people write it: Mo in French, for instance.</extracomment>
            <translation>%1 Mt</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is a file system such as Btrfs.</extracomment>
            <translation>%1, salattu</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Käynnistysosiolle ei ole tilaa.&lt;/b&gt; Tällä levyllä on jo neljä pääosiota. Poista yksi tai käytä laajennetun osion sisällä olevaa osiota.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Tyhjennetään: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Lisää osio</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS-käynnistysalue</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Valitse käyttötarkoitus</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Poista</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Älä käytä</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI-käynnistystiedostot</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI-järjestelmä</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Salaa</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Tyhjennä ja alusta</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Luodaan yhdessä Wild OS:n järjestelmäosion kanssa tässä BIOS-tietokoneessa. Käynnistysohjelma säilyttää täällä osan itsestään.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Luodaan yhdessä Wild OS:n järjestelmäosion kanssa. Sillä on se, mitä tietokone tarvitsee ennen levysalasanan kirjoittamista, joten sitä ei koskaan salata.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Tarvitaan uutta osiota varten</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Uusi osio</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Muu osio (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Määritä levyt itse</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Yhteinen Windowsin kanssa</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Koko</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Sivutus</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Kumoa kaikki muutokset</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Käyttää samaa salasanaa kuin järjestelmä</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS:n käynnistystiedostot</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS -järjestelmä</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Luodaan %n uusi osio.</numerusform>
                <numerusform>Luodaan %n uutta osiota.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Sekä Windows että Wild OS käynnistyvät täältä. Wild OS lisää oman käynnistysmerkintänsä eikä muuta mitään muuta.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows ja sen tiedostot pysyvät ennallaan.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windowsin tiedot</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windowsin palautus</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Varattu Windowsille</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windowsin käynnistystiedostot</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Poistaa osion sisällön ja aloittaa alusta</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Tiedostosi (Koti)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>GPT-levyltä käynnistämiseen BIOS-tietokoneissa</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>liitetty kohtaan %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>ei Wild OS:n tuntemaa tiedostojärjestelmää</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>ei vielä alustettu</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>käytetään, kun muisti on täynnä</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>käytetään, kun muisti on täynnä, salattu</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 käytössä</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Valitse, mihin levyn kutakin osaa käytetään.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Valitse, mihin uutta osiota käytetään.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Vapaa tila</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Säilytä ennallaan</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Uusi</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Valitse yksi levyn osa Wild OS -järjestelmälle.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Koko (Gt)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Käyttötarkoitus: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS haluaa järjestelmälleen %1. Tämä toimii, mutta tila voi täyttyä.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Mitään ei poisteta, ja luodaan %n uusi osio.</numerusform>
                <numerusform>Mitään ei poisteta, ja luodaan %n uutta osiota.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Mitään ei poisteta.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows ja sen tiedostot. Jos haluat tehdä tilaa sen rinnalle, palaa takaisin ja valitse Säilytä Windows ja lisää Wild OS. Jos poistat osion täällä, Windows ja sen tiedostot poistetaan.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Asennusohjelma ei voinut alustaa osiota %1 levyllä ”%2”.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Asennusohjelmaa ei suoriteta järjestelmänvalvojan oikeuksilla.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Järjestelmässä ei ole tarpeeksi työmuistia. Vähintään %1 Gt vaaditaan.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Levytilaa ei ole riittävästi. Vähintään %1 Gt tarvitaan.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Apua asennukseen</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Asennus kestää noin 10 minuuttia. Mikään levylläsi ei muutu, ennen kuin painat viimeisessä vaiheessa Asenna, joten voit ensin rauhassa katsella.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Kieli ja näppäimistö</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Valitse asettelu, joka on painettu näppäimiisi, ja kokeile sitä kentässä. Se on tärkeää levysalasanan takia, sillä kirjoitat sen ennen kuin mitään muuta ladataan.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tämä tietokone</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Tarkistaa tämän tietokoneen. Oranssi merkki tarkoittaa asetusta, joka on muutettava Windowsissa, ennen kuin Wild OS mahtuu sen rinnalle. Windowsin korvaaminen ei vaadi näitä muutoksia.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Käyttöönotto</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Muutama kysymys siitä, miten aiot käyttää tätä tietokonetta. Ohitetut kohdat voi määrittää myöhemmin Asetuksissa.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Asennuspaikka</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Säilytä Windows ja jaa levy, korvaa se tai määritä osiot itse.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Levysalasana</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Lukitsee kaiken, kun tietokone on sammutettu. Palautusavain on varakeino, jos salasana unohtuu.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Jälkeenpäin</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Kun tietokone käynnistyy uudelleen, Wild OS kysyy alueen, Wi-Fi-verkon ja tilin ja voi tuoda tiedostosi Windowsista.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Mikä vaihtoehto sopii minulle?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Säilytä Windows ja lisää Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Paras, jos tarvitset Windowsia vielä silloin tällöin. Molemmat pysyvät levyllä, ja aina kun käynnistät tietokoneen, valitset, kumpi käynnistyy. Windows säilyttää tiedostonsa, ja Wild OS:lle antamasi tila otetaan Windowsin vapaasta tilasta.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Korvaa Windows Wild OS:llä</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Paras, jos et enää tarvitse Windowsia. Kaikki levyllä oleva poistetaan, joten kopioi tiedostosi ensin USB-asemalle tai verkkotallennustilaan. Wild OS saa koko levyn.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Korvaa osio</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Paras, jos olet jo tehnyt osion Wild OS:lle tai haluat sen toisen järjestelmän tilalle. Valitset yhden osion, ja vain se tyhjennetään. Kaikki, mitä Wild OS tarvitsee, menee sen sisään.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Määritä levyt itse</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Osioita tunteville: päätä, mihin levyn kutakin osaa käytetään, minkä kokoinen se on ja salataanko se.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Virtualisoinnin ottaminen käyttöön</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows-ohjelmat toimivat Windowsin kopiossa, joka tarvitsee suorittimen virtualisointia. Se on asetus tietokoneen laiteohjelmistossa eli valikossa, jonka tietokone näyttää ennen kuin mitään käynnistyy. Sen ottaminen käyttöön ei muuta mitään muuta.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Asetuksen nimi</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V tai SVM Mode. Se on yleensä kohdassa Advanced, CPU Configuration tai Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Käynnistä tietokone uudelleen. Paina käynnistyksen aikana näppäintä, jonka tietokone näyttää kohdalle Setup tai BIOS. Se on usein F2, Delete, F10 tai Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Etsi virtualisointiasetus ja aseta sen arvoksi Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Tallenna ja poistu, yleensä F10-näppäimellä, ja käynnistä tämä asennusohjelma uudelleen.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Asennusohjelman käynnistäminen UEFI-tilassa</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Tämä asennusohjelma käynnistettiin vanhalla tavalla, vanhassa BIOS-tilassa (legacy). Wild OS asentuu niinkin hyvin, mutta huijauksenestoa käyttävät pelit tarvitsevat tietokoneen, joka on käynnistetty nykyaikaisella tavalla eli UEFI-tilassa, ja Secure Bootin.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Käynnistä tietokone uudelleen USB-muistitikku paikallaan. Paina käynnistyksen aikana käynnistysvalikon näppäintä. Se on usein F12, F11, F8 tai Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Valitse USB-muistitikun kohta, jonka alussa on UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Jos UEFI-kohtaa ei ole, avaa laiteohjelmiston asetukset (usein F2 tai Delete), poista CSM tai Legacy Support käytöstä, tallenna ja yritä uudelleen.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>BitLockerin keskeyttäminen Windowsissa</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker on Windowsin oma aseman salaus. Kun se on käytössä, mikään Windowsin ulkopuolinen ei voi turvallisesti pienentää Windows-asemaa, ja Wild OS tekee tilaa juuri pienentämällä sitä. Keskeytys kestää, kunnes Windows seuraavan kerran käynnistyy uudelleen. Sen jälkeen Windows ottaa sen itse takaisin käyttöön.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Ennen kuin aloitat</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Varmista, että tiedät Microsoft-tilisi salasanan tai että sinulla on BitLocker-palautusavain. Windows voi kysyä sitä.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Käynnistä tietokone uudelleen ja käynnistä Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Avaa Asetukset, sitten Tietosuoja ja suojaus ja sitten Laitesalaus. Etsi joissakin versioissa sen sijaan Käynnistä-valikosta ”BitLockerin hallinta”.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Valitse Keskeytä suojaus (tai poista Laitesalaus käytöstä) ja vahvista.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Käynnistä tietokone Windowsista uudelleen suoraan tähän asennusohjelmaan ja paina Tarkista uudelleen.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Nopean käynnistyksen poistaminen käytöstä Windowsissa</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Nopea käynnistys on Windowsin asetus. Kun sammutat tietokoneen, Windows ei sulkeudu oikeasti: se tallentaa itsensä levylle ja jättää Windows-aseman käyttöön. Jos asemaa sitten muutetaan toisesta järjestelmästä, tiedostoja voi kadota tai vioittua. Kun nopea käynnistys ei ole käytössä, Windows käynnistyy muutaman sekunnin hitaammin ja sammuu kunnolla.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Käynnistä Windows ja avaa Ohjauspaneeli, sitten Laitteisto ja äänet ja sitten Virranhallinta-asetukset.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Valitse vasemmalta ”Valitse virtapainikkeiden toiminnot”.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Valitse ”Muuta asetuksia, jotka eivät ole tällä hetkellä käytettävissä”.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Poista valinta kohdasta ”Ota nopea käynnistys käyttöön” ja paina Tallenna muutokset.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Sammuta Windows, käynnistä tämä asennusohjelma uudelleen ja paina Tarkista uudelleen.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Windowsin sammuttaminen kokonaan</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows ei viimeksi sammunut loppuun asti, joten sen asema on merkitty yhä käytössä olevaksi. Merkintä poistuu, kun Windows sammutetaan kunnolla.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Käynnistä Windows ja kirjaudu sisään.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Pidä Vaihto-näppäintä painettuna, kun valitset Käynnistä-valikosta Sammuta.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Käynnistä tämä asennusohjelma uudelleen ja paina Tarkista uudelleen.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Tilan tekeminen Windowsissa</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS tarvitsee 40 Gt, jotka otetaan Windows-aseman vapaasta tilasta. Windows säilyttää sen, mitä se jo käyttää.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Käynnistä Windows ja avaa Asetukset, sitten Järjestelmä ja sitten Tallennustila.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Käytä kohtaa Puhdistussuositukset, tyhjennä Roskakori ja siirrä suuret tiedostot, kuten videot, toiselle asemalle.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Kun vapaata tilaa on vähintään 45 Gt, käynnistä tämä asennusohjelma uudelleen ja paina Tarkista uudelleen.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>Tietoja levysalasanasta</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS salaa oman osuutensa levystä. Ilman levysalasanaa tai palautusavainta kukaan ei voi lukea sen sisältöä, ei edes se, joka irrottaa levyn.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Palautusavain</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Toinen tapa avata levyn lukitus. Tallenna se USB-muistitikulle tai kirjoita se muistiin asennuksen lopussa ja säilytä se erillään tästä tietokoneesta.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Ilman salausta</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Käynnistyy hieman nopeammin, mutta kuka tahansa, jolla on tietokoneesi, voi lukea tiedostosi.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Asennusloki</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Sulje</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB-asema</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Asemaa ei voitu avata. Kokeile toista.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS -palautusavain</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Tämä avaa sen tietokoneen levyn lukituksen, johon asensit Wild OS:n, jos levysalasana joskus unohtuu. Säilytä se muualla kuin kyseisen tietokoneen luona.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Avainta ei voitu kirjoittaa asemalle. Kokeile toista.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Tallenna lisenssin kopio</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Tekstitiedostot (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Lisenssitiedostoa ei voitu lukea.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Lisenssiä ei voitu tallentaa sinne. Kokeile toista kansiota tai asemaa.</translation>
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
            <translation>GNU General Public License, versio 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Versio 3, 29. kesäkuuta 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Koko teksti muuttamattomana. Vain englanniksi.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>Lisenssitiedosto puuttuu tästä järjestelmästä. GNU General Public License on osoitteessa gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Kohdat 15 ja 16 käsittelevät takuuta ja vastuuta. Kopio asennetaan Wild OS:n mukana.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Tallenna kopio</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Sulje</translation>
        </message>
    </context>
    <context>
        <name>PartitionSplitterWidget</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>Space kept for %1</source>
            <extracomment>The name of a slider, for a screen reader. %1 is the other system (Windows).</extracomment>
            <translation>Säilytettävä tila: %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Kerätään järjestelmän tietoja…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Mitään uusista osioista ei voi salata. Palaa takaisin ja poista salaus käytöstä tai luo uusi Wild OS -järjestelmäosio.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Ei ole levyä, jolle Wild OS:n voisi asentaa.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Levysalasanaa, jolla levy lukittaisiin, ei ole.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Tuloste:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Komento ei tuottanut tulostetta.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Huonot parametrit prosessin kutsuun.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Komento &lt;i&gt;%1&lt;/i&gt; kaatui.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Komento &lt;i&gt;%1&lt;/i&gt; ei valmistunut %2 sekunnissa.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Komennon &lt;i&gt;%1&lt;/i&gt; käynnistäminen epäonnistui.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Komento &lt;i&gt;%1&lt;/i&gt; päättyi koodiin %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Ulkoinen komento kaatui.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Ulkoinen komento ei valmistunut.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Ulkoisen komennon käynnistäminen epäonnistui.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Ulkoinen komento päättyi virheisiin.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Sisäinen virhe käynnistettäessä komentoa.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Tämä levy</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Asennusohjelma ei voinut muuttaa osion %1 kokoa levyllä ”%2”.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Asennusohjelma ei voinut asettaa lippuja osiolle %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Näytä miten</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>Mikään tässä tietokoneessa ei ole vielä muuttunut.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Mikään ei ole vielä muuttunut.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Tarkistetaan</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Tarkista uudelleen</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Takaisin</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Asenna</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Jatka</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Käynnistä uudelleen nyt</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Sulje asennusohjelma</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Voit silti korvata Windowsin muuttamatta näitä.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Hyväksy Microsoftin ehdot, niin Windows määritetään heti asennuksen jälkeen.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Myöhemmin tämä löytyy Asetuksista kohdasta Windows-sovellukset.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Myöhemmin tämä löytyy Asetuksista kohdasta Pelaaminen.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Myöhemmin nämä löytyvät Storesta.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Levylläsi ei muutu mitään ennen viimeistä vaihetta.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Tili luodaan uudelleenkäynnistyksen jälkeen.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Voit jättää sen käyntiin ja palata myöhemmin.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Jatka tallentamalla avain tai kirjoittamalla se muistiin.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Aloita alusta</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Jatka tekemällä uusi USB-tikku.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Asennuspaikka</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Asennus</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Asenna Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Apua valintaan</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Hae apua</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Virheenkorjaustiedot</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Sulje asennusohjelma</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Käyttöönotto</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-ohjelmat</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Pelit</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Sovellukset</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Kysymykset</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Kieli ja näppäimistö</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Ehdot</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tämä tietokone</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Levysalasana</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows käyttää BitLockeria</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windowsin nopea käynnistys on käytössä</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Suojattu käynnistys on käytössä</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Toimii akulla</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Kytke tietokone verkkovirtaan ennen asennusta. Jos akku loppuu kesken, Wild OS ei käynnisty.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Kytketty verkkovirtaan</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows ei sammunut kokonaan</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Riittävästi tilaa</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1 Gt vapaana asemalla Windows (C:). Wild OS tarvitsee 40 Gt.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Suojattu käynnistys ei ole käytössä</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS toimii kummassakin tapauksessa. Sitä ei tarvitse muuttaa.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS voidaan asentaa näinkin. Mitään ei tarvitse muuttaa.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) on melkein täynnä</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windowsissa on %1 Gt vapaana. Wild OS tarvitsee siitä 40 Gt, jotta se mahtuu Windowsin rinnalle.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Levylläsi (%1 Gt) on tilaa. Wild OS tarvitsee 40 Gt.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Ei tarpeeksi tilaa</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS tarvitsee vähintään 40 Gt:n levyn. Suurimmassa täällä on %1 Gt.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windowsin oma asemansalaus. Keskeytä se Windowsissa, jotta asemaa voidaan pienentää.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Se jättää Windowsin puoliksi lepotilaan, mikä voi vahingoittaa toisesta järjestelmästä avattuja tiedostoja.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS toimii sen kanssa, joten jätä se käyttöön.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Pidä tietokone kytkettynä verkkovirtaan, kunnes asennus on valmis.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Asema on edelleen merkitty käytössä olevaksi, joten sitä ei voi vielä pienentää. Sammuta Windows ensin kunnolla.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tämä tietokone käynnistyy vanhassa BIOS-tilassa</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Tämä USB-tikku on vioittunut</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Joitakin sen tiedostoja ei voi lukea, joten asennus epäonnistuisi. Lataa Wild OS uudelleen ja tee uusi tikku.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Suojaa tiedostosi</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Levysalasana</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Liian lyhyt</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Heikko</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Kohtalainen</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Hyvä</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Vahva</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Kirjoita se uudelleen</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Salasanat täsmäävät</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Salasanat eivät vielä täsmää</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Luo palautusavain</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS lukitsee oman osansa levystä salasanalla, joka kirjoitetaan aina, kun tietokone käynnistyy.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Salaa tämä levy</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Suositus. Ilman salasanaa kukaan ei voi lukea levyn sisältöä.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Kuka tahansa, jolla on tämä tietokone tai joka irrottaa sen levyn, voi lukea tiedostosi.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Käytä vähintään 8 merkkiä.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Varakeino, jos salasana unohtuu. Avain tallennetaan tai kirjoitetaan muistiin lopuksi.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Jos sekä salasana että palautusavain katoavat, kukaan ei voi palauttaa tiedostojasi, emme edes me.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Jos salasana katoaa, kukaan ei voi palauttaa tiedostojasi, emme edes me.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Salausta ei voi ottaa käyttöön myöhemmin ilman uutta asennusta.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS on asennettu</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Palautusavaimesi</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Tallenna USB-muistitikulle</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Olen kirjoittanut sen muistiin</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Etsi uudelleen</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Palautusavainta ei voitu lisätä, joten vain levysalasanasi avaa levyn lukituksen.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Asennus ei valmistunut</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Yksi asia ennen uudelleenkäynnistystä. Säilytä tämä avain muualla kuin tällä tietokoneella.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Käynnistä uudelleen nyt. Seuraavaksi luodaan tili ja yhdistetään Wi-Fiin.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Irrota USB-muistitikku ja käynnistä sitten uudelleen. Seuraavaksi luodaan tili, yhdistetään Wi-Fiin ja tuodaan tiedostosi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Irrota USB-muistitikku ja käynnistä sitten uudelleen. Seuraavaksi luodaan tili ja yhdistetään Wi-Fiin.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Se avaa levyn lukituksen, jos salasana unohtuu. Avain näytetään vain tämän kerran.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, liitettynä</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Tallenna tähän</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB-muistitikkua ei löytynyt</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Liitä jokin muu USB-muistitikku kuin se, jolla Wild OS on, ja valitse Etsi uudelleen.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Kirjoitit palautusavaimen muistiin.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Palautusavain tallennettiin USB-muistitikulle.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Kun tietokone käynnistyy, voit valita valikosta Wild OS:n tai Windowsin.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Kun tietokone käynnistyy, voit valita valikosta Wild OS:n tai toisen järjestelmäsi.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Asennus pysähtyi levyn valmistelun aikana. Käynnistysvalikkoon ei lisätty mitään.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Asennus pysähtyi, kun levyä lukittiin salasanallasi. Käynnistysvalikkoon ei lisätty mitään.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Asennus pysähtyi järjestelmätiedostojen kopioinnin aikana. Käynnistysvalikkoon ei lisätty mitään.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Asennus pysähtyi, kun valintojasi otettiin käyttöön. Käynnistysvalikkoon ei lisätty mitään.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Asennus pysähtyi käynnistysvalikon määrityksen aikana.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Mikä meni vikaan</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Mitä kannattaa kokeilla</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Käytä toista USB-porttia tai tee muistitikku uudelleen toisella tietokoneella ja aloita sitten alusta.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Aloita alusta. Jos asennus pysähtyy samaan kohtaan, pyydä apua osoitteessa wildos.io ja lähetä loki.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Kaikki tiedot</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Tallennettu nimellä installation.log tämän istunnon kotikansioon.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Loki kertoo vaihe vaiheelta, mitä asennusohjelma teki.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Avaa loki</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Lisenssiä ei hyväksytty</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS asennetaan vain, kun ensimmäisen sivun ruutu on valittu. Mitään tässä tietokoneessa ei ole muutettu.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Palautusavainta ei voitu lisätä</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Asennusohjelma kadotti levysalasanan tai palautusavaimen, ennen kuin se ehti lisätä avaimen.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Asennusohjelma ei löytänyt salattua osiota, johon sen voisi lisätä.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup ei voinut lisätä sitä kohteeseen {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Asenna Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Järjestelmän asennusohjelma</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Asenna Wild OS tähän tietokoneeseen</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>asenna;asennus;asennusohjelma;calamares;setup;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Hae asetteluja</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Mikään asettelu ei vastaa hakua ”%1”</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Valitse kieli ja näppäimistö</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS käyttää näitä tästä lähtien, myös asennuksen jälkeen.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Kieli</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Hae kieliä</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Mikään kieli ei vastaa hakua ”%1”</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Näppäimistö</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Kokeile näppäimiä</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Kirjoita muutama kirjain ja merkki, esimerkiksi %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Levysalasana kirjoitetaan tällä näppäimistöllä, joten tarkista siinä käytettävät merkit.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Vapaa ohjelmisto ilman takuuta</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Saat käyttää, kopioida, muuttaa ja jakaa</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Se toimitetaan sellaisenaan, ilman takuuta</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Kukaan ei lupaa, että Wild OS toimii tässä tietokoneessa, sopii tiettyyn tarkoitukseen tai on virheetön.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Sen tekijät eivät ole vastuussa</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Varmuuskopioi ennen kuin jatkat</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Asennus muuttaa levyäsi. Kopioi ensin turvalliseen paikkaan kaikki, mitä et voi menettää.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Lue koko lisenssi</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS on ilmainen ja perustuu avoimeen lähdekoodiin. Lue ennen asennusta, mitä se tarkoittaa.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Julkaistu GNU General Public License -lisenssillä, versio 3 tai uudempi. Ei maksua eikä tiliä.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Jos tiedostoja tai töitä katoaa tai tietokone ei käynnisty, projekti ja sen tekijät eivät ole vastuussa lain sallimissa rajoissa.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Hyväksyn, että Wild OS toimitetaan ilman takuuta ja että asennan sen omalla vastuullani.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Muilla ohjelmistoilla on omat ehtonsa: Brave, laiteohjaimet ja kaikki Storesta lisättävä. Windows-ohjelmat vaativat oman Windows-lisenssin, ja niihin sovelletaan Microsoftin ehtoja.</translation>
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
            <translation>Sähköposti ja Kalenteri</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Muistiinpanot</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Käyttöönotto</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-ohjelmat</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Pelit</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Sovellukset</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Aito Windowsin kopio toimii poissa näkyvistä. Sen ohjelmat näkyvät Käynnistä-valikossa kuten muutkin sovellukset.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Valitse, mistä hankit pelisi. Wild OS asentaa valitsemasi ja ottaa käyttöön kaiken, mitä ne tarvitsevat.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Haluatko käyttää Windows-ohjelmia?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Tässä tietokoneessa on %1 Gt muistia ja tähän tarvitaan 8 Gt, joten tätä ei voi ottaa käyttöön tällä tietokoneella.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Haluatko pelata pelejä?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Valmistelee tämän tietokoneen Steamia varten. Useimmat Windows-pelit toimivat täällä ilman Windowsia.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Valitsen itse</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Minkä selaimen haluat?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Miten Wild OS:n pitäisi toimia?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Täysi kokemus</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Lasitehosteet, animaatiot ja pienoisohjelmat, viritetty nopeiksi. Paras, kun muistia on vähintään 8 Gt.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Muistia säästävä</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Vähemmän toimintaa taustalla, ja käyttämätön muisti pakataan. Paras vanhemmille tietokoneille.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Pystyykö tämä tietokone siihen?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Muisti</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>%1 Gt tässä tietokoneessa. Tarvitaan 8 Gt.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualisointi</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Käytössä.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Poistettu käytöstä tämän tietokoneen laiteohjelmistossa. Se on otettava ensin käyttöön, mihin menee vain hetki.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows-lisenssi</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Tämän tietokoneen mukana tuli Windows 11 Pro, joten sen omaa lisenssiä käytetään. Sinun ei tarvitse ostaa mitään.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tämän tietokoneen mukana tuli Windows Home. Sinulta pyydetään Windows 11 Pro -tuoteavainta käyttöönoton aikana.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tämän tietokoneen mukana tuli Windows-lisenssi, joten sitä käytetään. Jos se on Windows Home -lisenssi, sinulta pyydetään Windows 11 Pro -tuoteavainta käyttöönoton aikana.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Valintasi</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windowsin käytettävissä oleva muisti</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Vain kun jokin Windows-ohjelma on auki</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Käyttöönoton ajankohta</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Noin 35 minuuttia taustalla. Voit käyttää tietokonetta sillä aikaa</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Heti asennuksen jälkeen</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Aloitan sen myöhemmin</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Hyväksyn Microsoftin lisenssiehdot: %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Suurin kauppa. Useimmat sen Windows-pelit toimivat täällä sellaisinaan.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games ja GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Molemmat yhdessä paikassa Heroic-sovelluksen kautta.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Käynnistetty nykyaikaisella tavalla</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Käynnistetty vanhalla tavalla</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Tämä asennusohjelma käynnistettiin UEFI-tilassa.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Suojattu käynnistys</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Poissa käytöstä. Wild OS opastaa sinua sen käyttöönotossa asennuksen jälkeen.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Turvasiru</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Tässä tietokoneessa on TPM 2.0 -siru.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Nämä pelit tarvitsevat TPM 2.0 -sirun, eikä tässä tietokoneessa ole sellaista.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Ei</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Kyllä</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Asiakirjat</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Taulukot</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Esitykset</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>Sähköposti, tapahtumat, yhteystiedot ja tehtävät</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Pikaiset muistiinpanot ja luettelot</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Viisi kysymystä. Kaikkia vastauksia voi muuttaa myöhemmin Asetuksissa.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Poista käytöstä se, mitä et halua. Kaikki on edelleen saatavilla Storessa.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Esimerkiksi Microsoft Office. Taustalla toimii aito Windowsin kopio. Vaatii 45 Gt levytilaa ja Windows 11 Pro -lisenssin.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Haluatko Wild OS:n toimistosovellukset?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Sähköposti ja Kalenteri sekä Muistiinpanot. Musiikki, Videot, PDF ja Kaappaus tulevat joka tapauksessa.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Kaikki</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Ei mitään</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave on valmiina ja estää mainokset ja seurannan.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 asennetaan, kun kirjaudut sisään ensimmäisen kerran, ja siitä tulee oletusselain.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Tästä tietokoneesta ei löytynyt lisenssiä. Sinulta pyydetään Windows 11 Pro -tuoteavainta käyttöönoton aikana.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Lue Microsoftin ehdot</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Verkkopelit, joissa on huijauksenesto</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Jotkin pelit käynnistyvät vain tietokoneella, joka voi todistaa, ettei sitä ole peukaloitu. Tämä valmistelee tietokoneen niitä varten.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Tukeeko tämä tietokone huijauksenestoa?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Huijauksenesto ei voi toimia vanhassa BIOS-tilassa. Käynnistä asennusohjelma ensin uudelleen UEFI-tilassa.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steamin ja monien pelien tarvitsema 32-bittinen tuki otetaan käyttöön puolestasi.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Valmistele levy</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Valmistellaan levyä</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Salaus</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Lukitaan levy salasanallasi</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Järjestelmätiedostot</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Kopioidaan järjestelmätiedostoja</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Asetukset</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Käynnistysvalikko</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Määritetään käynnistysvalikkoa</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Tämä vaihe on yhä kesken. Joissakin tietokoneissa tässä kestää muutama minuutti.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Tämä vaihe on yhä kesken, tähän mennessä %n minuutti. Joissakin tietokoneissa tässä kestää muutama minuutti.</numerusform>
                <numerusform>Tämä vaihe on yhä kesken, tähän mennessä %n minuuttia. Joissakin tietokoneissa tässä kestää muutama minuutti.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Asennetaan Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Tämä kestää noin 10 minuuttia. Voit jättää sen käyntiin ja palata myöhemmin.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Viimeistely</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Lasketaan jäljellä olevaa aikaa</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Noin minuutti jäljellä</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Noin %n minuutti jäljellä</numerusform>
                <numerusform>Noin %n minuuttia jäljellä</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Asennuksen edistyminen</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Ei käytössä</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Valmis</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Nyt</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Viimeisenä</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Seuraavana</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Otetaan käyttöön kieli, näppäimistö ja valintasi</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Kaikki alkaa tästä</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Paina Windows-näppäintä ja kirjoita. Käynnistä löytää tämän tietokoneen sovellukset, tiedostot ja asetukset, eikä mikään kirjoittamasi poistu siltä.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Sähköposti ja kalenteri valmiina</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Lisää sähköpostitilisi kerran, niin viestit, tapahtumat ja yhteystiedot ovat yhdessä paikassa.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Avaa nykyiset tiedostosi</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write ja Slides avaavat ja tallentavat Excel-, Word- ja PowerPoint-tiedostoja.</translation>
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
            <translation>Valmiina asentamaan</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 Gt</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, ei salattu</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Minne</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Toinen järjestelmä</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Tyhjennetään</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Ei mitään</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Kaikki tällä levyllä</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Muuta</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Huijauksenesto</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-ohjelmat</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 ja %2 viidestä toimistosovelluksesta</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Mukana</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Kirjautumisen jälkeen</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, määritetään taustalla</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Ei muuta määritettävää</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Tämä on viimeinen vaihe, ennen kuin levylläsi muutetaan mitään.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, ilman toimistosovelluksia</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 ja kaikki toimistosovellukset</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, muistia säästävä</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, täysi kokemus</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Windowsin rinnalle, Windowsin uusi koko on %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Toisen järjestelmän rinnalle, sen uusi koko on %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Tilalle: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Windowsin tilalle</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Koko levy</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Määrittämäsi osiot</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, salattu</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Mukaan lukien Windows sekä kaikki sen tiedostot ja ohjelmat.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Mukaan lukien toinen järjestelmä ja kaikki sen tiedostot.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Kieli</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, näppäimistö: %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Kestää noin 10 minuuttia. Pidä tietokone kytkettynä verkkovirtaan.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Tarkistetaan tätä tietokonetta.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS:ää ei voi asentaa tähän tietokoneeseen</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Tämä tietokone</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Yksi asia on muutettava Windowsissa, ennen kuin Wild OS mahtuu sen rinnalle. Windowsin korvaaminen ei vaadi muutoksia.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Kaksi asiaa on muutettava Windowsissa, ennen kuin Wild OS mahtuu sen rinnalle. Windowsin korvaaminen ei vaadi kumpaakaan.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Kolme asiaa on muutettava Windowsissa, ennen kuin Wild OS mahtuu sen rinnalle. Windowsin korvaaminen ei vaadi niistä yhtäkään.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Yksi asia vaatii huomiotasi.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Kaikki on valmista Wild OS:ää varten.</translation>
        </message>
    </context>
</TS>
