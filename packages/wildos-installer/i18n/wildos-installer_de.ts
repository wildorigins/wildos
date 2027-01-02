<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="de">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Installationsprogramm schließen?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Nichts, was Sie hier ausgewählt haben, wird gespeichert, und Ihr Datenträger bleibt, wie er ist.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Fehler</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Installation gescheitert</translation>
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
            <translation>%1 ist auf diesem Datenträger bereits installiert. Eine erneute Installation ersetzt es und alles andere auf dem Datenträger.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Startprogramm installieren auf:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Startpartition:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Keine Auslagerung</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 durch %2 ersetzen</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Eine Partition ersetzen</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>&amp;Datenträger</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>Auslagerungsdatei</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Auf diesem Speichergerät befindet sich bereits ein Betriebssystem, aber die Partitionstabelle &lt;strong&gt;%1&lt;/strong&gt; unterscheidet sich von den erforderlichen &lt;strong&gt;%2&lt;/strong&gt;&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Ein Teil dieses Datenträgers wird von der Live-Sitzung verwendet, daher kann Wild OS ihn nicht ändern. Wählen Sie einen anderen Datenträger.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Dieser Datenträger gehört zu einem RAID-Verbund, der nicht läuft, daher kann Wild OS ihn nicht ändern. Wählen Sie einen anderen Datenträger.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Wir haben %1 auf diesem Computer gefunden, aber %2 kann daneben keinen Platz schaffen. Vielleicht fehlt freier Speicherplatz, oder BitLocker sperrt das Laufwerk.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Wir haben andere Systeme auf diesem Computer gefunden, aber %1 kann daneben keinen Platz schaffen.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Wo soll %1 installiert werden?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>ein anderes System</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 und Windows-Programme brauchen %2. Geben Sie %1 mehr Platz, oder schalten Sie Windows-Programme unter „Ihre Einrichtung“ aus.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 wird mit allen Dateien darauf gelöscht.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 wird mit %2 an Dateien darauf gelöscht.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 bekommt %2 für sich und Windows-Programme und %3 für Ihre Dateien.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 bekommt %2 für sich und %3 für Ihre Dateien.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 bekommt den gesamten Datenträger. %2 und alle Dateien darauf werden gelöscht.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 bekommt den gesamten Datenträger. Die anderen Systeme und alle Dateien darauf werden gelöscht.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 behält %2 und belegt heute %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 braucht %2. Geben Sie ihm mehr Platz.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Wählen Sie Partitionen und ihren Zweck aus. Für erfahrene Benutzer.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Kopieren Sie zuerst alles, was Sie behalten möchten.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Alles auf dem Datenträger wird gelöscht, auch was bereits darauf ist (%1) und Ihre Dateien.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Alles auf dem Datenträger wird gelöscht.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Alles auf diesem Datenträger wird gelöscht, einschließlich %1 und aller Dateien und Programme darauf. Kopieren Sie zuerst alles, was Sie behalten möchten.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Alles auf diesem Datenträger wird gelöscht, einschließlich %1 und der Dateien und Programme darauf (%2). Kopieren Sie zuerst alles, was Sie behalten möchten.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Alles auf diesem Datenträger wird gelöscht.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Alles auf diesem Datenträger wird gelöscht. Kopieren Sie zuerst alles, was Sie behalten möchten.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Je die Hälfte</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Wie viel soll %1 bekommen?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Wird gerade verwendet. Werfen Sie sie in Dateien aus und starten Sie das Installationsprogramm neu.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Sie ist Teil eines größeren Volumes.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 behalten und %2 hinzufügen</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Die anderen Systeme behalten und %1 hinzufügen</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Erst verfügbar, wenn Windows 40 GB frei hat. Siehe „Dieser PC“.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Erst verfügbar, wenn die Windows-Einstellungen unter „Dieser PC“ geändert sind.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Sonst wird auf diesem Datenträger nichts gelöscht.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Es wird nichts gelöscht.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Empfohlen, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Datenträger selbst einrichten</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Minimum, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Die Systeme auf diesem Datenträger starten davon.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Diese können nicht ersetzt werden</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Dieser PC hat einen Datenträger mit %1, auf dem %2 ist.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Dieser PC hat einen Datenträger mit %1, auf dem kein anderes System ist.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Dieser PC hat einen Datenträger mit %1, auf dem andere Systeme sind.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Dies ist ein Datenträger mit %1, auf dem %2 ist.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Dies ist ein Datenträger mit %1, auf dem kein anderes System ist.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Dies ist ein Datenträger mit %1, auf dem andere Systeme sind.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Auf diesem älteren Datenträgertyp (MBR) ist kein Platz für die zusätzlichen Partitionen, die %1 braucht.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Zu klein. %1 braucht %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Gesamten Datenträger verwenden</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Welche Partition soll %1 ersetzen?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Sie wählen die Partition. Sie wird gelöscht, %1 kommt an ihre Stelle und die anderen bleiben.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Bei jedem Start des PCs wählen Sie aus, welches System Sie verwenden. Es wird nichts gelöscht.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Dieser Computer erfüllt nicht die Mindestvoraussetzungen für die Installation von %1.&lt;br/&gt;Installation kann nicht fortgesetzt werden.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Das Installationsprogramm scheiterte beim Erstellen der Partition auf Datenträger '%1'.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Das Installationsprogramm konnte die Partitionstabelle auf %1 nicht erstellen.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Das Installationsprogramm konnte Partition %1 nicht löschen.</translation>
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
            <translation>%1, verschlüsselt</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Kein Platz für eine Startpartition.&lt;/b&gt; Dieser Datenträger hat bereits vier Hauptpartitionen. Löschen Sie eine, oder verwenden Sie eine Partition innerhalb der erweiterten Partition.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Wird gelöscht: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Partition hinzufügen</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS-Startbereich</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Verwendungszweck wählen</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Löschen</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Nicht verwenden</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI-Startdateien</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI-System</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Verschlüsseln</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Löschen und formatieren</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Wird auf diesem BIOS-Computer zusammen mit der Wild OS-Systempartition erstellt. Das Startprogramm legt hier einen Teil von sich ab.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Wird zusammen mit der Wild OS-Systempartition erstellt. Sie enthält, was der Computer vor der Eingabe des Festplattenkennworts braucht, und wird deshalb nie verschlüsselt.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Für eine neue Partition erforderlich</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Neue Partition</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Andere Partition (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Datenträger selbst einrichten</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Mit Windows gemeinsam genutzt</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Größe</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Auslagerung</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Alle Änderungen rückgängig machen</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Verwendet dasselbe Kennwort wie das System</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS-Startdateien</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS-System</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>%n neue Partition wird erstellt.</numerusform>
                <numerusform>%n neue Partitionen werden erstellt.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows und Wild OS starten beide von hier. Wild OS fügt seinen eigenen Starteintrag hinzu und ändert sonst nichts.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows und seine Dateien bleiben, wie sie sind.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows-Daten</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows-Wiederherstellung</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Für Windows reserviert</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows-Startdateien</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Löscht den Inhalt und beginnt von vorn</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Ihre Dateien (Persönlicher Ordner)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>zum Starten von GPT auf BIOS-Computern</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>eingehängt unter %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>kein Dateisystem, das Wild OS kennt</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>noch nicht formatiert</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>wird verwendet, wenn der Arbeitsspeicher voll ist</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>wird verwendet, wenn der Arbeitsspeicher voll ist, verschlüsselt</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 belegt</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Wählen Sie aus, wofür jeder Teil des Datenträgers ist.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Wählen Sie aus, wofür die neue Partition ist.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Freier Speicherplatz</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Unverändert lassen</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Neu</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Wählen Sie einen Teil des Datenträgers für das Wild OS-System aus.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Größe in GB</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>%1 verwenden für</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS möchte %1 für sein System. Es geht auch so, aber der Platz kann knapp werden.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Es wird nichts gelöscht und %n neue Partition erstellt.</numerusform>
                <numerusform>Es wird nichts gelöscht, und %n neue Partitionen werden erstellt.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Es wird nichts gelöscht.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows und seine Dateien. Um daneben Platz zu schaffen, gehen Sie zurück und wählen Sie „Windows behalten und Wild OS hinzufügen“, oder löschen Sie die Partition hier, um alles darauf zu löschen.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Das Formatieren von Partition %1 auf Datenträger '%2' ist fehlgeschlagen.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Das Installationsprogramm wird nicht mit Administratorrechten ausgeführt.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Das System hat nicht genug Arbeitsspeicher. Es wird mindestens %1 GiB benötigt.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Zu wenig Speicherplatz auf der Festplatte. Es wird mindestens %1 GiB benötigt.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Hilfe zur Installation</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Die Installation dauert etwa 10 Minuten. Auf Ihrem Datenträger ändert sich nichts, bis Sie im letzten Schritt auf „Installieren“ klicken. Sie können sich also zuerst in Ruhe umsehen.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Sprache und Tastatur</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Wählen Sie das Layout, das auf Ihre Tasten gedruckt ist, und probieren Sie es im Feld aus. Das ist wichtig für das Festplattenkennwort, das Sie eingeben, bevor irgendetwas anderes geladen wird.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Dieser PC</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Prüft diesen Computer. Eine orange Markierung steht für eine Einstellung, die Sie in Windows ändern müssen, bevor Wild OS daneben Platz findet. Wenn Sie Windows ersetzen, ist nichts davon nötig.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ihre Einrichtung</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Ein paar Fragen dazu, wie Sie diesen PC nutzen werden. Was Sie überspringen, können Sie später in den Einstellungen einrichten.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Installationsort</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Behalten Sie Windows und teilen Sie den Datenträger auf, ersetzen Sie Windows, oder richten Sie Partitionen selbst ein.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Festplattenkennwort</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Sperrt alles, wenn der Computer aus ist. Der Wiederherstellungsschlüssel ist ein zweiter Zugang, falls Sie das Kennwort vergessen.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Danach</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Nach dem Neustart fragt Wild OS nach Region, WLAN und Konto und kann Ihre Dateien aus Windows übernehmen.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Was ist das Richtige für mich?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Windows behalten und Wild OS hinzufügen</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Am besten, wenn Sie Windows noch ab und zu brauchen. Beide bleiben auf dem Datenträger, und bei jedem Einschalten wählen Sie aus, welches startet. Windows behält seine Dateien, und der Platz, den Sie Wild OS geben, kommt aus dem freien Speicherplatz von Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Windows durch Wild OS ersetzen</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Am besten, wenn Sie Windows nicht mehr brauchen. Alles auf dem Datenträger wird gelöscht. Kopieren Sie Ihre Dateien deshalb zuerst auf ein USB-Laufwerk oder in einen Onlinespeicher. Wild OS bekommt den gesamten Datenträger.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Eine Partition ersetzen</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Am besten, wenn Sie schon eine Partition für Wild OS angelegt haben oder es anstelle eines anderen Systems möchten. Sie wählen eine Partition, und nur diese wird gelöscht. Alles, was Wild OS braucht, kommt dort hinein.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Datenträger selbst einrichten</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Für alle, die sich mit Partitionen auskennen: Legen Sie fest, wofür jeder Teil des Datenträgers ist, wie groß er ist und ob er verschlüsselt wird.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Virtualisierung einschalten</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows-Programme laufen in einer Kopie von Windows, die die Virtualisierung des Prozessors braucht. Das ist eine Einstellung in der Firmware des PCs, also in dem Menü, das er anzeigt, bevor irgendetwas startet. Durch das Einschalten ändert sich sonst nichts.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>So heißt die Einstellung</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V oder SVM Mode. Meist finden Sie sie unter Advanced, CPU Configuration oder Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Starten Sie den Computer neu. Drücken Sie beim Start die Taste, die für Setup oder BIOS angezeigt wird, oft F2, Delete (Entf), F10 oder Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Suchen Sie die Einstellung für die Virtualisierung, und setzen Sie sie auf Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Speichern und beenden Sie, meist mit F10, und starten Sie dieses Installationsprogramm erneut.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Installationsprogramm im UEFI-Modus starten</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Dieses Installationsprogramm wurde auf die alte Art gestartet, im Legacy-BIOS-Modus. Wild OS lässt sich so problemlos installieren, aber Spiele mit Anti-Cheat brauchen einen PC, der auf die moderne Art startet, also mit UEFI und Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Starten Sie den Computer mit eingestecktem USB-Stick neu. Drücken Sie beim Start die Taste für das Bootmenü, oft F12, F11, F8 oder Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Wählen Sie den Eintrag des USB-Sticks aus, der mit UEFI beginnt.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Wenn es keinen UEFI-Eintrag gibt, öffnen Sie die Firmware-Einstellungen (oft mit F2 oder Delete/Entf), schalten Sie CSM oder Legacy Support aus, speichern Sie, und versuchen Sie es erneut.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>BitLocker in Windows anhalten</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker ist die Laufwerkverschlüsselung von Windows. Solange sie eingeschaltet ist, kann nichts außerhalb von Windows das Windows-Laufwerk sicher verkleinern, und genau so schafft Wild OS Platz. Das Anhalten gilt nur bis zum nächsten Neustart von Windows, danach schaltet Windows den Schutz von selbst wieder ein.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Bevor Sie beginnen</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Vergewissern Sie sich, dass Sie das Kennwort Ihres Microsoft-Kontos kennen oder Ihren BitLocker-Wiederherstellungsschlüssel haben. Windows fragt möglicherweise danach.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Starten Sie den Computer neu, und starten Sie Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Öffnen Sie „Einstellungen“, dann „Datenschutz und Sicherheit“ und dann „Geräteverschlüsselung“. Suchen Sie bei manchen Editionen stattdessen im Startmenü nach „BitLocker verwalten“.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Wählen Sie „Schutz anhalten“ (oder schalten Sie die Geräteverschlüsselung aus), und bestätigen Sie.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Starten Sie von Windows aus direkt wieder in dieses Installationsprogramm, und klicken Sie dann auf „Erneut prüfen“.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Schnellstart in Windows ausschalten</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Der Schnellstart ist eine Windows-Einstellung. Beim Herunterfahren wird Windows nicht wirklich beendet: Es speichert sich selbst auf dem Datenträger, und das Windows-Laufwerk bleibt in Verwendung. Wird dieses Laufwerk dann von einem anderen System aus geändert, können Dateien verloren gehen oder beschädigt werden. Ohne Schnellstart startet Windows ein paar Sekunden langsamer und fährt richtig herunter.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Starten Sie Windows, und öffnen Sie die „Systemsteuerung“, dann „Hardware und Sound“ und dann „Energieoptionen“.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Wählen Sie links „Auswählen, was beim Drücken von Netzschaltern geschehen soll“.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Wählen Sie „Einige Einstellungen sind momentan nicht verfügbar“.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Deaktivieren Sie „Schnellstart aktivieren“, und klicken Sie auf „Änderungen speichern“.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Fahren Sie Windows herunter, starten Sie dieses Installationsprogramm erneut, und klicken Sie auf „Erneut prüfen“.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Windows vollständig herunterfahren</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows wurde beim letzten Mal nicht vollständig heruntergefahren, daher ist sein Laufwerk noch als verwendet markiert. Richtiges Herunterfahren behebt das.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Starten Sie Windows, und melden Sie sich an.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Halten Sie die Umschalttaste gedrückt, während Sie im Startmenü „Herunterfahren“ auswählen.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Starten Sie dieses Installationsprogramm erneut, und klicken Sie auf „Erneut prüfen“.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>In Windows Platz schaffen</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS braucht 40 GB aus dem freien Speicherplatz des Windows-Laufwerks. Windows behält, was es bereits belegt.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Starten Sie Windows, und öffnen Sie „Einstellungen“, dann „System“ und dann „Speicher“.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Nutzen Sie die „Bereinigungsempfehlungen“, leeren Sie den Papierkorb, und verschieben Sie große Dateien wie Videos auf ein anderes Laufwerk.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Wenn mindestens 45 GB frei sind, starten Sie dieses Installationsprogramm erneut, und klicken Sie auf „Erneut prüfen“.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>Über das Festplattenkennwort</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS verschlüsselt seinen Teil des Datenträgers. Ohne das Festplattenkennwort oder den Wiederherstellungsschlüssel ist der Inhalt unlesbar, selbst für jemanden, der den Datenträger ausbaut.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Der Wiederherstellungsschlüssel</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Eine zweite Möglichkeit, den Datenträger zu entsperren. Speichern Sie ihn am Ende der Installation auf einem USB-Stick, oder schreiben Sie ihn auf, und bewahren Sie ihn nicht bei diesem Computer auf.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Nicht verschlüsseln</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Startet etwas schneller, aber jeder, der Ihren Computer hat, kann Ihre Dateien lesen.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Installationsprotokoll</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Schließen</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB-Laufwerk</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Dieses Laufwerk konnte nicht geöffnet werden. Versuchen Sie es mit einem anderen.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS-Wiederherstellungsschlüssel</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Damit entsperren Sie den Datenträger des Computers, auf dem Sie Wild OS installiert haben, falls das Festplattenkennwort einmal vergessen wird. Bewahren Sie ihn getrennt von diesem Computer auf.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Der Schlüssel konnte nicht auf dieses Laufwerk geschrieben werden. Versuchen Sie es mit einem anderen.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Kopie der Lizenz speichern</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Textdateien (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Die Lizenzdatei konnte nicht gelesen werden.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Die Lizenz konnte dort nicht gespeichert werden. Versuchen Sie es mit einem anderen Ordner oder Laufwerk.</translation>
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
            <translation>GNU General Public License, Version 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Version 3, 29. Juni 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Der vollständige, unveränderte Text. Nur auf Englisch.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>Die Lizenzdatei fehlt auf diesem System. Die GNU General Public License finden Sie unter gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Die Abschnitte 15 und 16 behandeln Gewährleistung und Haftung. Eine Kopie wird mit Wild OS installiert.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Kopie speichern</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Schließen</translation>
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
            <translation>Platz, der für %1 bleibt</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Systeminformationen sammeln…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Keine der neuen Partitionen kann verschlüsselt werden. Gehen Sie zurück und schalten Sie die Verschlüsselung aus, oder erstellen Sie eine neue Wild OS-Systempartition.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Es gibt keinen Datenträger, auf dem Wild OS installiert werden kann.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Es gibt kein Festplattenkennwort, mit dem der Datenträger gesperrt werden kann.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Ausgabe:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Dieser Befehl hat keine Ausgabe erzeugt.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Ungültige Parameter für Prozessaufruf.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Programm &lt;i&gt;%1&lt;/i&gt; abgestürzt.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Programm &lt;i&gt;%1&lt;/i&gt; konnte nicht innerhalb von %2 Sekunden abgeschlossen werden.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Das Programm &lt;i&gt;%1&lt;/i&gt; konnte nicht gestartet werden.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Befehl &lt;i&gt;%1&lt;/i&gt; beendet mit Exit-Code %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Externes Programm abgestürzt.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Externes Programm konnte nicht abgeschlossen werden.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Externes Programm konnte nicht gestartet werden.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Externes Programm mit Fehlern beendet.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Interner Fehler beim Starten des Programms.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Dieser Datenträger</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Das Installationsprogramm konnte die Größe von Partition %1 auf Datenträger '%2' nicht ändern.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Das Installationsprogramm konnte keine Markierungen für Partition %1 setzen.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>So geht's</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>An diesem PC wurde noch nichts geändert.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Es wurde noch nichts geändert.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Wird geprüft</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Erneut prüfen</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Zurück</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Installieren</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Weiter</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Jetzt neu starten</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Installationsprogramm schließen</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Sie können Windows trotzdem ersetzen, ohne diese Einstellungen zu ändern.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Akzeptieren Sie die Bedingungen von Microsoft, damit Windows direkt nach der Installation eingerichtet wird.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Später finden Sie das in den Einstellungen unter Windows-Apps.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Später finden Sie das in den Einstellungen unter Spiele.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Später finden Sie diese Apps im Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Bis zum letzten Schritt ändert sich nichts auf Ihrem Datenträger.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Ihr Konto erstellen Sie nach dem Neustart.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Sie können es laufen lassen und später zurückkommen.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Speichern Sie den Schlüssel, oder schreiben Sie ihn auf, um fortzufahren.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Von vorn beginnen</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Erstellen Sie einen neuen USB-Stick, um fortzufahren.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Installationsort</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Installieren</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Wild OS installieren</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Hilfe bei der Auswahl</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Hilfe erhalten</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Debuginformationen</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Installationsprogramm schließen</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ihre Einrichtung</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-Programme</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Spiele</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Apps</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Fragen</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Sprache und Tastatur</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Bedingungen</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Dieser PC</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Festplattenkennwort</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows verwendet BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Der Windows-Schnellstart ist eingeschaltet</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot ist eingeschaltet</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Akkubetrieb</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Schließen Sie den Computer vor der Installation an das Stromnetz an. Wenn der Akku mittendrin leer wird, startet Wild OS nicht.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Am Stromnetz</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows wurde nicht vollständig heruntergefahren</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Genug Speicherplatz</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1 GB frei auf Windows (C:). Wild OS braucht 40 GB.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot ist ausgeschaltet</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS funktioniert so oder so. Sie müssen nichts ändern.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS lässt sich auch so installieren. Sie müssen nichts ändern.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) ist fast voll</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows hat %1 GB frei. Davon braucht Wild OS 40 GB, um neben Windows Platz zu finden.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Ihr Datenträger mit %1 GB hat genug Platz. Wild OS braucht 40 GB.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Nicht genug Speicherplatz</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS braucht einen Datenträger mit mindestens 40 GB. Der größte hier hat %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Die Laufwerkverschlüsselung von Windows. Halten Sie sie in Windows an, damit das Laufwerk verkleinert werden kann.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Damit bleibt Windows im Halbschlaf. Das kann Dateien beschädigen, die von einem anderen System aus geöffnet werden.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS kommt damit zurecht, lassen Sie es also eingeschaltet.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Lassen Sie ihn angeschlossen, bis die Installation fertig ist.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Das Laufwerk ist noch als verwendet markiert und kann deshalb noch nicht verkleinert werden. Fahren Sie Windows zuerst richtig herunter.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Dieser PC startet im alten BIOS-Modus</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Dieser USB-Stick ist beschädigt</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Einige Dateien darauf sind nicht lesbar, die Installation würde fehlschlagen. Laden Sie Wild OS erneut herunter und erstellen Sie einen neuen Stick.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Ihre Dateien schützen</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Festplattenkennwort</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Zu kurz</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Schwach</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Mittel</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Gut</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Stark</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Noch einmal eingeben</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Kennwörter stimmen überein</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Kennwörter stimmen noch nicht überein</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Wiederherstellungsschlüssel erstellen</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS sperrt seinen Teil des Datenträgers mit einem Kennwort, das Sie bei jedem Start des PCs eingeben.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Datenträger verschlüsseln</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Empfohlen. Ohne das Kennwort kann niemand lesen, was darauf gespeichert ist.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Jeder, der diesen PC hat oder den Datenträger ausbaut, kann Ihre Dateien lesen.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Verwenden Sie mindestens 8 Zeichen.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Ein zweiter Zugang, falls Sie das Kennwort vergessen. Am Ende speichern Sie ihn oder schreiben ihn auf.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Wenn Sie das Kennwort und den Wiederherstellungsschlüssel verlieren, kann niemand Ihre Dateien zurückholen, auch wir nicht.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Wenn Sie das Kennwort verlieren, kann niemand Ihre Dateien zurückholen, auch wir nicht.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Später lässt sich die Verschlüsselung nur durch eine Neuinstallation einschalten.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS ist installiert</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Ihr Wiederherstellungsschlüssel</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Auf einem USB-Stick speichern</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Ich habe ihn aufgeschrieben</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Erneut suchen</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Der Wiederherstellungsschlüssel konnte nicht hinzugefügt werden, daher entsperrt nur Ihr Festplattenkennwort den Datenträger.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Die Installation wurde nicht abgeschlossen</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Noch etwas vor dem Neustart. Bewahren Sie diesen Schlüssel nicht auf diesem PC auf, sondern woanders.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Starten Sie jetzt neu. Danach erstellen Sie Ihr Konto und verbinden sich mit dem WLAN.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Ziehen Sie den USB-Stick ab, und starten Sie dann neu. Danach erstellen Sie Ihr Konto, verbinden sich mit dem WLAN und übernehmen Ihre Dateien.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Ziehen Sie den USB-Stick ab, und starten Sie dann neu. Danach erstellen Sie Ihr Konto und verbinden sich mit dem WLAN.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Er entsperrt den Datenträger, wenn Sie Ihr Kennwort vergessen. Er wird nur dieses eine Mal angezeigt.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, angeschlossen</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Hier speichern</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>Kein USB-Stick gefunden</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Schließen Sie einen anderen USB-Stick an als den, auf dem Wild OS ist, und klicken Sie dann auf „Erneut suchen“.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Sie haben Ihren Wiederherstellungsschlüssel aufgeschrieben.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Ihr Wiederherstellungsschlüssel wurde auf dem USB-Stick gespeichert.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Beim Start des PCs können Sie in einem Menü Wild OS oder Windows auswählen.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Beim Start des PCs können Sie in einem Menü Wild OS oder Ihr anderes System auswählen.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Die Installation wurde beim Vorbereiten des Datenträgers abgebrochen. Dem Bootmenü wurde nichts hinzugefügt.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Die Installation wurde beim Sperren des Datenträgers mit Ihrem Kennwort abgebrochen. Dem Bootmenü wurde nichts hinzugefügt.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Die Installation wurde beim Kopieren der Systemdateien abgebrochen. Dem Bootmenü wurde nichts hinzugefügt.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Die Installation wurde beim Anwenden Ihrer Auswahl abgebrochen. Dem Bootmenü wurde nichts hinzugefügt.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Die Installation wurde beim Einrichten des Bootmenüs abgebrochen.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Was schiefgelaufen ist</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Was Sie tun können</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Verwenden Sie einen anderen USB-Anschluss, oder erstellen Sie den Stick auf einem anderen Computer neu, und beginnen Sie dann von vorn.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Beginnen Sie von vorn. Wenn die Installation an derselben Stelle abbricht, bitten Sie auf wildos.io um Hilfe, und senden Sie das Protokoll mit.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Alle Details</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Gespeichert als installation.log im persönlichen Ordner dieser Sitzung.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Das Protokoll zeigt Schritt für Schritt, was das Installationsprogramm getan hat.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Protokoll öffnen</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Die Lizenz wurde nicht akzeptiert</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS wird nur installiert, wenn das Kästchen auf der ersten Seite aktiviert ist. An diesem Computer wurde nichts geändert.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Der Wiederherstellungsschlüssel konnte nicht hinzugefügt werden</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Dem Installationsprogramm ging das Festplattenkennwort oder der Wiederherstellungsschlüssel verloren, bevor es den Schlüssel hinzufügen konnte.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Das Installationsprogramm hat keine verschlüsselte Partition gefunden, zu der er hinzugefügt werden kann.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup konnte ihn nicht zu {} hinzufügen: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Wild OS installieren</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Systeminstallation</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Wild OS auf diesem Computer installieren</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>installieren;installation;installationsprogramm;calamares;setup;einrichten;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Layouts suchen</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Kein Layout entspricht „%1“</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Sprache und Tastatur auswählen</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS verwendet beides ab jetzt und auch nach der Installation.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Sprache</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Sprachen suchen</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Keine Sprache entspricht „%1“</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Tastatur</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Tasten ausprobieren</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Geben Sie ein paar Buchstaben und Zeichen ein, zum Beispiel %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Ihr Festplattenkennwort wird mit dieser Tastatur eingegeben. Prüfen Sie also die Zeichen, die darin vorkommen.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Freie Software, ohne Gewährleistung</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Nutzen, kopieren, ändern und weitergeben erlaubt</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Es wird ohne Gewährleistung bereitgestellt, so wie es ist</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Niemand verspricht, dass Wild OS auf diesem PC funktioniert, sich für eine bestimmte Aufgabe eignet oder fehlerfrei ist.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Die Menschen, die es entwickeln, haften nicht</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Sichern Sie Ihre Daten, bevor Sie fortfahren</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Die Installation ändert Ihren Datenträger. Kopieren Sie zuerst alles, was Sie auf keinen Fall verlieren dürfen, an einen sicheren Ort.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Vollständige Lizenz lesen</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS ist kostenlos und Open Source. Das bedeutet es für Sie, bevor Sie es installieren.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Veröffentlicht unter der GNU General Public License, Version 3 oder höher. Keine Gebühren und kein Konto.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Wenn Dateien oder Arbeit verloren gehen oder ein PC nicht startet, haften das Projekt und seine Mitwirkenden nicht, soweit das Gesetz es zulässt.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Ich akzeptiere, dass Wild OS ohne Gewährleistung bereitgestellt wird und ich es auf eigene Gefahr installiere.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Für andere Software gelten eigene Bedingungen: Brave, Hardwaretreiber und alles, was Sie aus dem Store hinzufügen. Für Windows-Programme brauchen Sie eine eigene Windows-Lizenz, und es gelten die Bedingungen von Microsoft.</translation>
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
            <translation>E-Mail und Kalender</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Notizen</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ihre Einrichtung</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-Programme</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Spiele</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Apps</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Eine echte Kopie von Windows läuft unsichtbar mit. Ihre Programme erscheinen im Startmenü wie jede andere App.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Wählen Sie aus, woher Ihre Spiele kommen. Wild OS installiert das Passende und schaltet ein, was dafür nötig ist.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Möchten Sie Windows-Programme nutzen?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Dieser PC hat %1 GB Arbeitsspeicher. Nötig sind 8 GB, deshalb lässt sich das hier nicht einschalten.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Möchten Sie Spiele spielen?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Richtet diesen PC für Steam ein. Die meisten Windows-Spiele laufen hier ohne Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Selbst auswählen</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Welchen Browser möchten Sie?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wie soll Wild OS laufen?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Volles Erlebnis</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Glaseffekte, Animationen und Widgets, auf Tempo abgestimmt. Am besten mit 8 GB Arbeitsspeicher oder mehr.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Speicherschonend</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Weniger Aktivität im Hintergrund, und ungenutzter Arbeitsspeicher wird komprimiert. Am besten für ältere PCs.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Schafft dieser PC das?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Arbeitsspeicher</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>%1 GB in diesem PC. Nötig sind 8 GB.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Virtualisierung</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Eingeschaltet.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>In der Firmware dieses PCs ausgeschaltet. Sie muss zuerst eingeschaltet werden, das dauert eine Minute.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows-Lizenz</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Dieser PC wurde mit Windows 11 Pro geliefert, daher wird seine eigene Lizenz verwendet. Sie müssen nichts kaufen.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Dieser PC wurde mit Windows Home geliefert. Bei der Einrichtung werden Sie nach einem Product Key für Windows 11 Pro gefragt.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Dieser PC wurde mit einer Windows-Lizenz geliefert, daher wird sie verwendet. Gilt sie für Windows Home, werden Sie bei der Einrichtung nach einem Product Key für Windows 11 Pro gefragt.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Ihre Auswahl</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Arbeitsspeicher für Windows</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Nur solange ein Windows-Programm geöffnet ist</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Zeitpunkt der Einrichtung</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Etwa 35 Minuten im Hintergrund. Sie können den PC währenddessen nutzen</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Direkt nach der Installation</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Ich starte sie später</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Ich akzeptiere die Lizenzbedingungen von Microsoft für %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Der größte Store. Die meisten Windows-Spiele dort laufen hier ohne Anpassung.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games und GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Beide an einem Ort, über die App Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Auf die moderne Art gestartet</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Auf die alte Art gestartet</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Dieses Installationsprogramm wurde im UEFI-Modus gestartet.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Secure Boot</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Ausgeschaltet. Wild OS führt Sie nach der Installation Schritt für Schritt durch das Einschalten.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Sicherheitschip</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Dieser PC hat einen TPM 2.0-Chip.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Diese Spiele brauchen einen TPM 2.0-Chip, und dieser PC hat keinen.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Nein</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Ja</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Dokumente</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Tabellen</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Präsentationen</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>E-Mails, Termine, Kontakte und Aufgaben</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Schnelle Notizen und Listen</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Fünf Fragen. Jede Antwort können Sie später in den Einstellungen ändern.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Schalten Sie aus, was Sie nicht möchten. Alles bleibt im Store verfügbar.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Zum Beispiel Microsoft Office, mit einer echten Kopie von Windows im Hintergrund. Benötigt 45 GB Speicherplatz und eine Lizenz für Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Möchten Sie die Office-Apps von Wild OS?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, E-Mail und Kalender sowie Notizen. Musik, Videos, PDF und Aufnehmen sind in jedem Fall dabei.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Alle</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Keine</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave ist bereits enthalten und blockiert Werbung und Tracker.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 wird bei Ihrer ersten Anmeldung installiert und als Standardbrowser festgelegt.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Auf diesem PC wurde keine gefunden. Bei der Einrichtung werden Sie nach einem Product Key für Windows 11 Pro gefragt.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Bedingungen von Microsoft lesen</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Onlinespiele mit Anti-Cheat</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Manche starten nur auf einem PC, der nachweisen kann, dass er nicht manipuliert wurde. Hiermit wird dieser PC darauf vorbereitet.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Schafft dieser PC Anti-Cheat?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Im alten BIOS-Modus kann Anti-Cheat nicht funktionieren. Starten Sie das Installationsprogramm zuerst im UEFI-Modus neu.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Die 32-Bit-Unterstützung, die Steam und viele Spiele brauchen, wird für Sie eingeschaltet.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Datenträger</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Datenträger wird vorbereitet</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Verschlüsselung</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Datenträger wird mit Ihrem Kennwort gesperrt</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Systemdateien</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Systemdateien werden kopiert</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Einstellungen</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Bootmenü</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Bootmenü wird eingerichtet</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Dieser Schritt läuft noch. Auf manchen Computern dauert er ein paar Minuten.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Dieser Schritt läuft noch, bisher %n Minute. Auf manchen Computern dauert er ein paar Minuten.</numerusform>
                <numerusform>Dieser Schritt läuft noch, bisher %n Minuten. Auf manchen Computern dauert er ein paar Minuten.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Wild OS wird installiert</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Das dauert etwa 10 Minuten. Sie können es laufen lassen und später zurückkommen.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Wird abgeschlossen</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Verbleibende Zeit wird berechnet</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Noch etwa eine Minute</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Noch etwa %n Minute</numerusform>
                <numerusform>Noch etwa %n Minuten</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Installationsfortschritt</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Aus</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Fertig</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Jetzt</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Zuletzt</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Als Nächstes</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Sprache, Tastatur und Ihre Auswahl werden angewendet</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Hier beginnt alles</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Drücken Sie die Windows-Taste, und tippen Sie los. Start findet Apps, Dateien und Einstellungen auf diesem PC, und nichts, was Sie eingeben, verlässt ihn.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>E-Mail und Kalender sind dabei</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Fügen Sie Ihre E-Mail-Konten einmal hinzu, und Sie haben Nachrichten, Termine und Kontakte an einem Ort.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Ihre vorhandenen Dateien öffnen</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write und Slides öffnen und speichern Dateien aus Excel, Word und PowerPoint.</translation>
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
            <translation>Bereit zur Installation</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, nicht verschlüsselt</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Ort</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Anderes System</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Wird gelöscht</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Nichts</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Alles auf diesem Datenträger</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Ändern</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Anti-Cheat</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows-Programme</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 und %2 der 5 Office-Apps</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>Enthält</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Nach der Anmeldung</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, Einrichtung im Hintergrund</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Nichts weiter einzurichten</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Das ist der letzte Schritt, bevor sich auf Ihrem Datenträger etwas ändert.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, ohne die Office-Apps</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 und alle Office-Apps</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, speicherschonend</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, volles Erlebnis</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Neben Windows, das auf %1 verkleinert wird</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Neben dem anderen System, das auf %1 verkleinert wird</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Anstelle von %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Anstelle von Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Der gesamte Datenträger</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Die von Ihnen eingerichteten Partitionen</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, verschlüsselt</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Einschließlich Windows und aller zugehörigen Dateien und Programme.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Einschließlich des anderen Systems und aller zugehörigen Dateien.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Sprache</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, Tastatur: %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Dauert etwa 10 Minuten. Lassen Sie den PC am Stromnetz.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Dieser Computer wird geprüft.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS kann auf diesem Computer nicht installiert werden</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Dieser PC</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>In Windows muss eine Sache geändert werden, bevor Wild OS daneben Platz findet. Wenn Sie Windows ersetzen, ist keine Änderung nötig.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>In Windows müssen zwei Dinge geändert werden, bevor Wild OS daneben Platz findet. Wenn Sie Windows ersetzen, ist beides nicht nötig.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>In Windows müssen drei Dinge geändert werden, bevor Wild OS daneben Platz findet. Wenn Sie Windows ersetzen, ist nichts davon nötig.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Eine Sache erfordert Ihre Aufmerksamkeit.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Alles ist bereit für Wild OS.</translation>
        </message>
    </context>
</TS>
