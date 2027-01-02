<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ru">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Закрыть программу установки?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Ваш выбор не сохранится, а диск останется таким, как есть.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Ошибка</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Установка завершилась неудачей</translation>
        </message>
    </context>
    <context>
        <name>ChoicePage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>%1 is already installed on this disk. Installing it again replaces it, and everything else on the disk.</source>
            <translation>%1 уже установлена на этом диске. Повторная установка заменит её и всё остальное на диске.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Установить загрузчик на:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Загрузочный раздел:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Без раздела подкачки</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Заменить %1 на %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Заменить раздел</translation>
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
            <translation>Файл подкачки</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Этот накопитель данных уже имеет операционную систему на нём, но разметка диска &lt;strong&gt;%1&lt;/strong&gt; отличается от нужной &lt;strong&gt;%2&lt;/strong&gt;. &lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Часть этого диска используется живым сеансом, поэтому Wild OS не может его изменить. Выберите другой диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Этот диск входит в RAID-массив, который не запущен, поэтому Wild OS не может его изменить. Выберите другой диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Мы нашли %1 на этом компьютере, но %2 не может освободить место рядом. Возможно, не хватает свободного места или диск заблокирован BitLocker.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Мы нашли на этом компьютере другие системы, но %1 не может освободить место рядом с ними.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Куда установить %1?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>другую систему</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>Для %1 и программ Windows нужно %2. Выделите для %1 больше места или выключите программы Windows на шаге «Ваша настройка».</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>Будет стёрто: %1 и все файлы на нём.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>Будет стёрто: %1 и файлы на нём (%2).</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 получит %2 для себя и программ Windows и %3 для ваших файлов.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 получит %2 для себя и %3 для ваших файлов.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 получит весь диск. %2 и все файлы этой системы будут стёрты.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 получит весь диск. Другие системы и все их файлы будут стёрты.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 сохранит %2, сейчас занято %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>Для %1 нужно %2. Выделите больше места.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Выберите разделы и назначение каждого из них. Для опытных пользователей.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Сначала скопируйте всё, что хотите сохранить.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Всё на диске будет стёрто, включая уже установленную там систему (%1) и ваши файлы.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Всё на диске будет стёрто.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Всё на этом диске будет стёрто, включая %1 и все файлы и программы на нём. Сначала скопируйте всё, что хотите сохранить.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Всё на этом диске будет стёрто, включая %1 и %2 файлов и программ на нём. Сначала скопируйте всё, что хотите сохранить.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Всё на этом диске будет стёрто.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Всё на этом диске будет стёрто. Сначала скопируйте всё, что хотите сохранить.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Поровну</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Сколько места выделить для %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Сейчас используется. Извлеките его в «Файлах» и запустите установщик снова.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Это часть большего тома.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Оставить %1 и добавить %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Оставить другие системы и добавить %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Недоступно, пока у Windows нет 40 ГБ свободного места. См. шаг «Этот компьютер».</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Недоступно, пока не изменены параметры Windows, указанные на шаге «Этот компьютер».</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Больше ничего на этом диске не стирается.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Ничего не будет стёрто.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Рекомендуется, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Настройка дисков вручную</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Минимум, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>С него запускаются системы на этом диске.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Эти заменить нельзя</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>На этом компьютере один диск на %1, на нём есть %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>На этом компьютере один диск на %1, других систем на нём нет.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>На этом компьютере один диск на %1, на нём есть другие системы.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Это диск на %1, на нём есть %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Это диск на %1, других систем на нём нет.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Это диск на %1, на нём есть другие системы.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>На диске этого старого типа (MBR) нет места для дополнительных разделов, которые нужны %1.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Слишком мал. Для %1 нужно %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Использовать весь диск</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Какой раздел заменит %1?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Раздел выбираете вы. Он стирается, %1 занимает его место, остальные остаются.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>При каждом запуске компьютера вы выбираете, какую систему использовать. Ничего не будет стёрто.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Этот компьютер не соответствует минимальным требованиям для установки %1.&lt;br/&gt;Установка не может быть продолжена.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Программа установки не смогла создать раздел на диске '%1'.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Программа установки не смогла создать таблицу разделов на %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Программе установки не удалось удалить раздел %1.</translation>
        </message>
    </context>
    <context>
        <name>DiskEditorPage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>%1 MB</source>
            <extracomment>A size. MB as people write it: Mo in French, for instance.</extracomment>
            <translation>%1 МБ</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is a file system such as Btrfs.</extracomment>
            <translation>%1, зашифровано</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Нет места для загрузочного раздела.&lt;/b&gt; На этом диске уже четыре основных раздела. Удалите один из них или используйте раздел внутри расширенного раздела.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Будет стёрто: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Добавить раздел</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>Загрузочная область BIOS</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Выберите назначение</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Удалить</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Не использовать</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>Файлы запуска EFI</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>Система EFI</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Шифровать</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Стереть и форматировать</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Создаётся вместе с системным разделом Wild OS на этом компьютере с BIOS. Здесь хранится часть программы запуска.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Создаётся вместе с системным разделом Wild OS. Здесь хранится то, что нужно компьютеру до ввода пароля диска, поэтому этот раздел никогда не шифруется.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Необходимо для нового раздела</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Новый раздел</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Другой раздел (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Настройка дисков вручную</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Общий с Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Размер</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Подкачка</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Отменить все изменения</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Используется тот же пароль, что и для системы</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Файлы запуска Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Система Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Будет создан %n новый раздел.</numerusform>
                <numerusform>Будут созданы %n новых раздела.</numerusform>
                <numerusform>Будет создано %n новых разделов.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Отсюда запускаются и Windows, и Wild OS. Wild OS добавляет свою запись запуска и больше ничего не меняет.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows и её файлы останутся как есть.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Данные Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Восстановление Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Зарезервировано Windows</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Файлы запуска Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Стирает всё содержимое и создаёт раздел с чистого листа</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Ваши файлы (Home)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>для запуска с GPT на компьютерах с BIOS</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>подключён в %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>файловая система неизвестна Wild OS</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>ещё не отформатирован</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>используется, когда память заполнена</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>используется, когда память заполнена, зашифровано</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Занято %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Выберите, для чего нужна каждая часть диска.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Выберите, для чего нужен новый раздел.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Свободное место</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Оставить как есть</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Новый</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Выберите одну часть диска для системы Wild OS.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Размер в ГБ</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Назначение: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS нужно %1 для системы. Так тоже будет работать, но место может закончиться.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Ничего не будет стёрто, будет создан %n новый раздел.</numerusform>
                <numerusform>Ничего не будет стёрто, будут созданы %n новых раздела.</numerusform>
                <numerusform>Ничего не будет стёрто, будет создано %n новых разделов.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Ничего не будет стёрто.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows и её файлы. Чтобы освободить место рядом, вернитесь назад и выберите «Оставить Windows и добавить Wild OS» или удалите её здесь, чтобы стереть.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Программе установки не удалось отформатировать раздел %1 на диске '%2'.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Установщик запущен без прав администратора.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>В системе недостаточно оперативной памяти. Требуется не менее %1 ГиБ.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Недостаточно места на диске. Требуется не менее %1 ГиБ.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Помощь с установкой</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Установка занимает около 10 минут. На диске ничего не изменится, пока вы не нажмёте «Установить» на последнем шаге, поэтому можно сначала всё посмотреть.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Язык и клавиатура</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Выберите раскладку, которая нанесена на ваши клавиши, и проверьте её в поле. Это важно для пароля диска, который вводится до загрузки всего остального.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Этот компьютер</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Проверка этого компьютера. Жёлтая метка означает параметр, который нужно изменить в Windows, чтобы Wild OS могла работать рядом с ней. Для замены Windows ничего из этого не нужно.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваша настройка</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Несколько вопросов о том, как вы будете пользоваться компьютером. Всё, что вы пропустите, можно настроить позже в «Параметрах».</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Куда установить</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Сохраните Windows и разделите диск, замените её или настройте разделы сами.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Пароль диска</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Блокирует всё, когда компьютер выключен. Ключ восстановления служит запасным способом входа, если вы забудете пароль.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>После установки</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>После перезагрузки Wild OS спросит о регионе, Wi-Fi и учётной записи и сможет перенести ваши файлы из Windows.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Какой вариант мне подходит?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Оставить Windows и добавить Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Лучший вариант, если Windows вам ещё иногда нужна. Обе системы остаются на диске, и при каждом включении вы выбираете, какая запустится. Windows сохраняет свои файлы, а место для Wild OS берётся из свободного места Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Заменить Windows на Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Лучший вариант, если Windows вам больше не нужна. Всё на диске будет стёрто, поэтому сначала скопируйте свои файлы на USB-накопитель или в облачное хранилище. Wild OS получит весь диск.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Заменить раздел</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Лучше всего, если вы уже создали раздел для Wild OS или хотите поставить её вместо другой системы. Вы выбираете один раздел, и стирается только он. Всё нужное Wild OS размещается внутри него.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Настройка дисков вручную</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Для тех, кто разбирается в разделах: решите, для чего нужна каждая часть диска, какого она размера и будет ли зашифрована.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Включение виртуализации</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Программы Windows работают в копии Windows, которой нужна виртуализация процессора. Это параметр во встроенном ПО компьютера, то есть в меню, доступном до запуска всего остального. Его включение больше ничего не меняет.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Как это называется</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V или SVM Mode. Обычно находится в разделе Advanced, CPU Configuration или Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Перезагрузите компьютер. Во время запуска нажмите клавишу, которую он показывает для Setup или BIOS: часто это F2, Delete, F10 или Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Найдите параметр виртуализации и установите для него значение Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Сохраните изменения и выйдите, обычно клавишей F10, а затем снова запустите эту программу установки.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Запуск программы установки в режиме UEFI</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Эта программа установки запущена по-старому, в режиме legacy BIOS. Wild OS нормально установится и так, но для игр с античитом нужен компьютер, запущенный современным способом, через UEFI, с включённым Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Перезагрузите компьютер с подключённым USB-накопителем. Во время запуска нажмите клавишу меню загрузки: часто это F12, F11, F8 или Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Выберите пункт USB-накопителя, который начинается с UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Если пункта UEFI нет, откройте параметры встроенного ПО (часто F2 или Delete), отключите CSM или поддержку Legacy, сохраните изменения и повторите попытку.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Приостановка BitLocker в Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker шифрует диски средствами самой Windows. Пока он включён, ничто за пределами Windows не может безопасно уменьшить диск Windows, а именно так Wild OS освобождает место. Приостановка действует до следующей перезагрузки Windows, затем Windows сама снова включает BitLocker.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Прежде чем начать</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Убедитесь, что вы знаете пароль своей учётной записи Майкрософт или что у вас есть ключ восстановления BitLocker. Windows может его запросить.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Перезагрузите компьютер и запустите Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Откройте «Параметры», затем «Конфиденциальность и защита», затем «Шифрование устройства». В некоторых выпусках вместо этого найдите в меню «Пуск» «Управление BitLocker».</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Выберите «Приостановить защиту» (или отключите шифрование устройства) и подтвердите.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Из Windows перезагрузитесь сразу в эту программу установки и нажмите «Проверить снова».</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Отключение быстрого запуска в Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Быстрый запуск является параметром Windows. При завершении работы Windows на самом деле не закрывается: она сохраняет своё состояние на диск и оставляет диск Windows используемым. Если затем изменить этот диск из другой системы, файлы могут быть потеряны или повреждены. Без быстрого запуска Windows запускается на несколько секунд медленнее и завершает работу полностью.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Запустите Windows и откройте «Панель управления», затем «Оборудование и звук», затем «Электропитание».</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Слева выберите «Действия кнопок питания».</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Выберите «Изменение параметров, которые сейчас недоступны».</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Снимите флажок «Включить быстрый запуск» и нажмите «Сохранить изменения».</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Завершите работу Windows, снова запустите эту программу установки и нажмите «Проверить снова».</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Полное завершение работы Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>В прошлый раз Windows не завершила работу до конца, поэтому её диск помечен как всё ещё используемый. Правильное завершение работы снимет эту пометку.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Запустите Windows и войдите в систему.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Удерживайте клавишу Shift, выбирая «Завершение работы» в меню «Пуск».</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Снова запустите эту программу установки и нажмите «Проверить снова».</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Освобождение места в Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS нужно 40 ГБ, они берутся из свободного места на диске Windows. То, что уже занято Windows, остаётся за ней.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Запустите Windows и откройте «Параметры», затем «Система», затем «Память».</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Воспользуйтесь разделом «Рекомендации по очистке», очистите корзину и переместите большие файлы, например видео, на другой диск.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Когда освободится не менее 45 ГБ, снова запустите эту программу установки и нажмите «Проверить снова».</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>О пароле диска</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS шифрует свою часть диска. Без пароля диска или ключа восстановления её содержимое невозможно прочитать, даже если вынуть диск из компьютера.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Ключ восстановления</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Второй способ разблокировать диск. Сохраните его на USB-накопитель или запишите в конце установки и храните отдельно от этого компьютера.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Без шифрования</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Запускается немного быстрее, но любой, у кого окажется ваш компьютер, сможет прочитать ваши файлы.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Журнал установки</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Закрыть</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB-накопитель</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Не удалось открыть этот накопитель. Попробуйте другой.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Ключ восстановления Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Он разблокирует диск компьютера, на который вы установили Wild OS, если пароль диска будет забыт. Храните его отдельно от этого компьютера.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Не удалось записать ключ на этот накопитель. Попробуйте другой.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Сохранить копию лицензии</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Текстовые файлы (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Не удалось прочитать файл лицензии.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Не удалось сохранить лицензию в этом месте. Попробуйте другую папку или другой диск.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>Стандартная общественная лицензия GNU</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>Стандартная общественная лицензия GNU, версия 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Версия 3, 29 июня 2007 г.</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Полный текст без изменений. Только на английском языке.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>В этой системе нет файла лицензии. Стандартная общественная лицензия GNU доступна по адресу gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Гарантии и ответственность описаны в разделах 15 и 16. Копия устанавливается вместе с Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Сохранить копию</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Закрыть</translation>
        </message>
    </context>
    <context>
        <name>PartitionSplitterWidget</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>Space kept for %1</source>
            <extracomment>The name of a slider, for a screen reader. %1 is the other system (Windows).</extracomment>
            <translation>Место, оставленное для %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Сбор сведений о системе...</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Ни один из новых разделов нельзя зашифровать. Вернитесь назад и отключите шифрование или создайте новый системный раздел Wild OS.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Нет диска, на который можно установить Wild OS.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Не задан пароль диска, которым его можно заблокировать.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Вывод:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Вывода из команды не последовало.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Неверные параметры для вызова процесса.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Сбой команды &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; не завершилась за %2 с.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Не удалось запустить команду &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Команда &lt;i&gt;%1&lt;/i&gt; завершилась с кодом %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Сбой внешней команды.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Не удалось завершить внешнюю команду.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Не удалось запустить внешнюю команду.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Внешняя команда завершилась с ошибками.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Внутренняя ошибка при запуске команды.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Этот диск</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Программе установки не удалось изменить размер раздела %1 на диске '%2'.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Установщик не смог установить флаги на раздел %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Показать, как это сделать</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>На этом ПК ещё ничего не изменено.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Ещё ничего не изменено.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Проверка</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Проверить снова</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Назад</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Установить</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Продолжить</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Перезагрузить сейчас</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Закрыть программу установки</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Заменить Windows можно и без этих изменений.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Примите условия Майкрософт, чтобы настроить Windows сразу после установки.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Позже это можно найти в «Параметрах», в разделе «Приложения Windows».</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Позже это можно найти в «Параметрах», в разделе «Игры».</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Позже их можно найти в Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>До последнего шага на диске ничего не изменится.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Учётную запись вы создадите после перезагрузки.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Можно отойти и вернуться позже.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Чтобы продолжить, сохраните ключ или запишите его.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Начать сначала</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Чтобы продолжить, создайте новый USB-накопитель.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Куда установить</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Установка</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Установка Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Помощь с выбором</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Справка</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Отладочные сведения</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Закрыть программу установки</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваша настройка</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Программы Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Игры</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Приложения</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Вопросы</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Язык и клавиатура</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Условия</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Этот компьютер</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Пароль диска</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows использует BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Быстрый запуск Windows включён</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Безопасная загрузка включена</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Работа от батареи</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Подключите компьютер к сети перед установкой. Если батарея разрядится на полпути, Wild OS не запустится.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Подключён к сети</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows не завершила работу полностью</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Достаточно места</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>В Windows (C:) свободно %1 ГБ. Wild OS нужно 40 ГБ.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Безопасная загрузка отключена</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS работает в любом случае. Ничего менять не нужно.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS устанавливается и так. Ничего менять не нужно.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Диск Windows (C:) почти заполнен</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>В Windows свободно %1 ГБ. Из них Wild OS нужно 40 ГБ, чтобы разместиться рядом с Windows.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>На вашем диске объёмом %1 ГБ достаточно места. Wild OS нужно 40 ГБ.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Недостаточно места</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS нужен диск объёмом не менее 40 ГБ. Самый большой диск здесь имеет объём %1 ГБ.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Собственное шифрование дисков Windows. Приостановите его в Windows, чтобы её диск можно было уменьшить.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Оставляет Windows в полусне, из-за чего могут повредиться файлы, открытые из другой системы.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS с этим работает, поэтому не отключайте.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Не отключайте компьютер от сети до конца установки.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Диск Windows всё ещё помечен как используемый, поэтому уменьшить его пока нельзя. Сначала полностью завершите работу Windows.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Этот компьютер запускается в устаревшем режиме BIOS</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Этот USB-накопитель повреждён</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Некоторые файлы на нём не читаются, и установка завершилась бы ошибкой. Скачайте Wild OS ещё раз и создайте новый накопитель.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Защитите свои файлы</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Пароль диска</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Слишком короткий</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Слабый</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Средний</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Хороший</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Надёжный</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Введите его ещё раз</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Пароли совпадают</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Пароли пока не совпадают</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Создать ключ восстановления</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS защищает свою часть диска паролем, который вы вводите при каждом запуске компьютера.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Зашифровать этот диск</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Рекомендуется. Без пароля никто не сможет прочитать то, что на нём хранится.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Любой, у кого окажется этот компьютер или кто вынет из него диск, сможет прочитать ваши файлы.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Используйте не менее 8 символов.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Запасной способ входа, если вы забудете пароль. Ключ вы сохраните или запишете в конце.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Если вы потеряете и пароль, и ключ восстановления, никто не сможет вернуть ваши файлы, даже мы.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Если вы потеряете пароль, никто не сможет вернуть ваши файлы, даже мы.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Включить шифрование позже без повторной установки нельзя.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS установлена</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Ваш ключ восстановления</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Сохранить на USB-накопитель</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Ключ записан</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Искать снова</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Не удалось добавить ключ восстановления, поэтому диск разблокируется только паролем диска.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Установка не завершена</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>И ещё одно перед перезагрузкой. Храните этот ключ отдельно от этого компьютера.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Перезагрузите компьютер. Затем вы создадите учётную запись и подключитесь к Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Извлеките USB-накопитель и перезагрузите компьютер. Затем вы создадите учётную запись, подключитесь к Wi-Fi и перенесёте свои файлы.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Извлеките USB-накопитель и перезагрузите компьютер. Затем вы создадите учётную запись и подключитесь к Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Он разблокирует диск, если вы забудете пароль. Ключ показывается только один раз, сейчас.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, подключён</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Сохранить сюда</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB-накопитель не найден</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Подключите другой USB-накопитель, не тот, на котором находится Wild OS, и нажмите «Искать снова».</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Вы записали ключ восстановления.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Ключ восстановления сохранён на USB-накопитель.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>При запуске компьютера в меню можно выбрать Wild OS или Windows.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>При запуске компьютера в меню можно выбрать Wild OS или другую систему.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Установка остановилась при подготовке диска. В меню запуска ничего не добавлено.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Установка остановилась при защите диска вашим паролем. В меню запуска ничего не добавлено.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Установка остановилась при копировании системных файлов. В меню запуска ничего не добавлено.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Установка остановилась при применении ваших настроек. В меню запуска ничего не добавлено.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Установка остановилась при настройке меню запуска.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Что пошло не так</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Что можно сделать</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Используйте другой USB-порт или создайте накопитель заново на другом компьютере, а затем начните сначала.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Начните сначала. Если установка остановится в том же месте, обратитесь за помощью на wildos.io и отправьте журнал.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Все сведения</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Сохранено как installation.log в домашней папке этого сеанса.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>В журнале шаг за шагом записано, что делала программа установки.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Открыть журнал</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Лицензия не принята</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS устанавливается только после того, как установлен флажок на первой странице. На этом компьютере ничего не изменено.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Не удалось добавить ключ восстановления</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Программа установки потеряла пароль диска или ключ восстановления до того, как смогла добавить ключ.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Программа установки не нашла зашифрованный раздел, к которому нужно добавить ключ.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>Программе cryptsetup не удалось добавить его в {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Установить Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Программа установки системы</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Установить Wild OS на этот компьютер</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>установить;установка;установщик;calamares;настройка;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Поиск раскладок</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Нет раскладки, соответствующей «%1»</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Выберите язык и клавиатуру</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS будет использовать их с этого момента и после установки.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Язык</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Поиск языков</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Нет языка, соответствующего «%1»</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Клавиатура</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Проверьте клавиши</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Введите несколько букв и символов, например %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Пароль диска вводится с этой клавиатуры, поэтому проверьте символы, которые в нём используете.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Свободное ПО без гарантий</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Используйте, копируйте, изменяйте и делитесь</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Предоставляется как есть, без гарантий</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Никто не обещает, что Wild OS будет работать на этом ПК, подойдёт для определённой задачи или не будет содержать ошибок.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Создатели не несут ответственности</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Сделайте резервную копию, прежде чем продолжить</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Установка изменяет ваш диск. Сначала скопируйте в надёжное место всё, что вам нельзя потерять.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Прочитать полный текст лицензии</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS бесплатна, и её исходный код открыт. Вот что это значит, прежде чем вы её установите.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Распространяется по лицензии GNU General Public License версии 3 или более поздней. Без оплаты и без учётной записи.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Если будут утрачены файлы или результаты работы либо компьютер не запустится, проект и его участники не несут ответственности в той мере, в какой это допускает закон.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Я принимаю, что Wild OS предоставляется без гарантий и что я устанавливаю её на свой страх и риск.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>У другого ПО свои условия: у Brave, драйверов оборудования и всего, что вы добавите из Store. Для программ Windows нужны ваша собственная лицензия Windows и согласие с условиями Майкрософт.</translation>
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
            <translation>Почта и Календарь</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Заметки</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваша настройка</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Программы Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Игры</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Приложения</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Настоящая копия Windows незаметно работает в фоновом режиме. Её программы появляются в меню «Пуск», как любые другие приложения.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Выберите, откуда ваши игры. Wild OS установит эти магазины и включит всё, что им нужно.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Хотите запускать программы Windows?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>На этом компьютере %1 ГБ памяти, а нужно 8 ГБ, поэтому включить это здесь нельзя.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Хотите играть в игры?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Подготовит этот компьютер для Steam. Большинство игр для Windows работают здесь без Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Выбрать самостоятельно</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Какой браузер вы хотите?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Как должна работать Wild OS?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Все возможности</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Стекло, анимация и мини-приложения, настроенные на скорость. Лучше всего при 8 ГБ памяти или больше.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Экономия памяти</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Меньше процессов в фоновом режиме и сжатие неиспользуемой памяти. Лучше всего для старых компьютеров.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Справится ли этот компьютер?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Память</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>На этом компьютере %1 ГБ. Нужно 8 ГБ.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Виртуализация</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Включена.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Отключена во встроенном ПО этого компьютера. Сначала её нужно включить, это займёт минуту.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Лицензия Windows</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Этот компьютер поставлялся с Windows 11 Pro, поэтому используется его собственная лицензия. Покупать ничего не нужно.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Этот компьютер поставлялся с Windows Home. Во время настройки потребуется ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Этот компьютер поставлялся с лицензией Windows, поэтому используется она. Если это лицензия Windows Home, во время настройки потребуется ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Ваш выбор</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Сколько памяти может занимать Windows</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Только пока открыта программа Windows</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Когда настроить</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Около 35 минут в фоновом режиме. В это время компьютером можно пользоваться</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Сразу после установки</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Запущу позже</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Я принимаю условия лицензии Майкрософт для %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Самый большой магазин. Большинство игр для Windows из него работают здесь без изменений.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games и GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Оба в одном месте, в приложении Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Современный запуск</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Запуск по-старому</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Эта программа установки запущена в режиме UEFI.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Безопасная загрузка</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Отключено. После установки Wild OS поможет шаг за шагом это включить.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Чип безопасности</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>На этом компьютере есть чип TPM 2.0.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Для этих игр нужен чип TPM 2.0, а на этом компьютере его нет.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Нет</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Да</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Документы</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Электронные таблицы</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Презентации</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>Почта, события, люди и задачи</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Быстрые заметки и списки</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Пять вопросов. Любой ответ можно позже изменить в «Параметрах».</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Отключите всё, что вам не нужно. Всё это останется в Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Например, Microsoft Office. В фоновом режиме работает настоящая копия Windows. Нужно 45 ГБ на диске и лицензия Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Нужны ли вам офисные приложения Wild OS?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Почта и Календарь, а также Заметки. Музыка, Видео, PDF и Capture устанавливаются в любом случае.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Все</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Нет</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave уже встроен и блокирует рекламу и трекеры.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 установится при первом входе и станет браузером по умолчанию.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>На этом компьютере не найдена. Во время настройки потребуется ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Прочитать условия Майкрософт</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Сетевые игры с античитом</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Некоторые запускаются только на компьютере, который может доказать, что в него не вмешивались. Этот параметр подготовит к ним компьютер.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Подходит ли этот компьютер для античита?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>В устаревшем режиме античит работать не может. Сначала перезапустите программу установки в режиме UEFI.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Поддержка 32-разрядных программ, нужная Steam и многим играм, включается автоматически.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Подготовка диска</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Подготовка диска</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Шифрование</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Защита диска вашим паролем</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Системные файлы</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Копирование системных файлов</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Параметры</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Меню запуска</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Настройка меню запуска</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Этот шаг ещё выполняется. На некоторых компьютерах он занимает несколько минут.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Этот шаг ещё выполняется, уже %n минуту. На некоторых компьютерах он занимает несколько минут.</numerusform>
                <numerusform>Этот шаг ещё выполняется, уже %n минуты. На некоторых компьютерах он занимает несколько минут.</numerusform>
                <numerusform>Этот шаг ещё выполняется, уже %n минут. На некоторых компьютерах он занимает несколько минут.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Установка Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Это займёт около 10 минут. Можно оставить компьютер работать и вернуться позже.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Завершение</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Расчёт оставшегося времени</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Осталось около минуты</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Осталось около %n минуты</numerusform>
                <numerusform>Осталось около %n минут</numerusform>
                <numerusform>Осталось около %n минут</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Ход установки</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Откл.</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Готово</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Сейчас</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>В конце</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Далее</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Применение языка, клавиатуры и ваших настроек</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Всё начинается здесь</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Нажмите клавишу Windows и начните вводить текст. «Пуск» найдёт приложения, файлы и параметры на этом компьютере, и ничего из введённого его не покинет.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Встроенные почта и календарь</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Добавьте учётные записи почты один раз, и все сообщения, события и люди будут в одном месте.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Открывайте свои файлы</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write и Slides открывают и сохраняют файлы Excel, Word и PowerPoint.</translation>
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
            <translation>Всё готово к установке</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, не зашифровано</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Где</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Другая система</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Будет стёрто</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Ничего</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Всё на этом диске</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Изменить</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Античит</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Программы Windows</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 и офисные приложения (%2 из 5)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>В комплекте</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>После входа</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, настройка в фоновом режиме</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Больше ничего настраивать не нужно</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Это последний шаг, прежде чем на диске что-либо изменится.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, без офисных приложений</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 и все офисные приложения</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, экономия памяти</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, все возможности</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Рядом с Windows, которая уменьшится до %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Рядом с другой системой, которая уменьшится до %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Вместо: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Вместо Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Весь диск</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Настроенные вами разделы</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, зашифровано</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Включая Windows и все её файлы и программы.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Включая другую систему и все её файлы.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Язык</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, клавиатура %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Займёт около 10 минут. Не отключайте компьютер от сети.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Проверка этого компьютера.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS нельзя установить на этот компьютер</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Этот компьютер</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Чтобы Wild OS могла работать рядом с Windows, в Windows нужно изменить один параметр. Для замены Windows ничего менять не нужно.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Чтобы Wild OS могла работать рядом с Windows, в Windows нужно изменить два параметра. Для замены Windows ничего менять не нужно.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Чтобы Wild OS могла работать рядом с Windows, в Windows нужно изменить три параметра. Для замены Windows ничего менять не нужно.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Кое-что требует вашего внимания.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Всё готово для Wild OS.</translation>
        </message>
    </context>
</TS>
