<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="uk">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Закрити програму встановлення?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Ваш вибір не збережеться, а диск залишиться таким, як є.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Помилка</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Помилка під час встановлення</translation>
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
            <translation>%1 уже встановлено на цьому диску. Повторне встановлення замінить її та все інше на диску.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Установити завантажувач на:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Розділ запуску:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Без резервної пам'яті</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Замінити %1 на %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Замінити розділ</translation>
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
            <translation>Файл підкачки</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>На пристрої для зберігання даних може бути інша операційна система, але його таблиця розділів &lt;strong&gt;%1&lt;/strong&gt; відрізняється від потрібної: &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Частину цього диска використовує живий сеанс, тому Wild OS не може його змінити. Виберіть інший диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Цей диск належить до RAID-масиву, який не запущено, тому Wild OS не може його змінити. Виберіть інший диск.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Ми знайшли %1 на цьому комп'ютері, але %2 не може звільнити місце поруч. Можливо, бракує вільного місця або диск заблоковано за допомогою BitLocker.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Ми знайшли на цьому комп'ютері інші системи, але %1 не може звільнити місце поруч із ними.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>Куди встановити %1?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>іншу систему</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>Для %1 і програм Windows потрібно %2. Виділіть для %1 більше місця або вимкніть програми Windows на кроці «Ваше налаштування».</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>Буде стерто: %1 і всі файли на ньому.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>Буде стерто: %1 і файли на ньому (%2).</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 отримає %2 для себе й програм Windows і %3 для ваших файлів.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 отримає %2 для себе й %3 для ваших файлів.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 отримає весь диск. %2 і всі файли цієї системи буде стерто.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 отримає весь диск. Інші системи й усі їхні файли буде стерто.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>Для %1 залишиться %2, зараз зайнято %3.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>Для %1 потрібно %2. Виділіть більше місця.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Виберіть розділи й призначення кожного з них. Для досвідчених користувачів.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Спершу скопіюйте все, що хочете зберегти.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Усе на диску буде стерто, зокрема вже встановлену %1 і ваші файли.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Усе на диску буде стерто.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>Усе на цьому диску буде стерто, зокрема %1 та всі її файли й програми. Спершу скопіюйте все, що хочете зберегти.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>Усе на цьому диску буде стерто, зокрема %1 та її файли й програми (%2). Спершу скопіюйте все, що хочете зберегти.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Усе на цьому диску буде стерто.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Усе на цьому диску буде стерто. Спершу скопіюйте все, що хочете зберегти.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Порівну</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>Скільки місця виділити для %1?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Зараз використовується. Вийміть його у «Файлах» і запустіть інсталятор знову.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Це частина більшого тому.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>Залишити %1 і додати %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Залишити інші системи й додати %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Недоступно, доки у Windows не буде 40 ГБ вільного місця. Див. крок «Цей ПК».</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>Недоступно, доки не змінено параметри Windows, указані на кроці «Цей ПК».</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Більше нічого на цьому диску не стирається.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Нічого не буде стерто.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Рекомендовано, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Налаштувати диски самостійно</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Найменше, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Системи на цьому диску запускаються з нього.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Ці замінити не можна</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>На цьому комп'ютері один диск на %1, на ньому є %2.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>На цьому комп'ютері один диск на %1, інших систем на ньому немає.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>На цьому комп'ютері один диск на %1, на ньому є інші системи.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Це диск на %1, на ньому є %2.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Це диск на %1, інших систем на ньому немає.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Це диск на %1, на ньому є інші системи.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>На диску цього старішого типу (MBR) немає місця для додаткових розділів, потрібних %1.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Замалий. Для %1 потрібно %2.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Використати весь диск</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>Який розділ замінить %1?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Розділ обираєте ви. Він стирається, %1 займає його місце, а решта залишаються.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Під час кожного запуску комп'ютера ви вибираєте, якою системою користуватися. Нічого не буде стерто.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Цей комп'ютер не задовольняє мінімальні вимоги до встановлення %1.&lt;br/&gt;Неможливо продовжувати процес встановлення.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Засобу встановлення не вдалося створити розділ на диску «%1».</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Засобу встановлення не вдалося створити таблицю розділів на %1.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Засобу встановлення не вдалося вилучити розділ %1.</translation>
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
            <translation>&lt;b&gt;Немає місця для розділу запуску.&lt;/b&gt; На цьому диску вже чотири основні розділи. Видаліть один із них або скористайтеся розділом усередині розширеного розділу.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Буде стерто: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Додати розділ</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>Область запуску BIOS</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Виберіть призначення</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Видалити</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Не використовувати</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>Файли запуску EFI</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>Система EFI</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Шифрувати</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Стерти й форматувати</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Створюється разом із системним розділом Wild OS на цьому комп'ютері з BIOS. Тут зберігається частина програми запуску.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Створюється разом із системним розділом Wild OS. Тут зберігається те, що потрібно комп'ютеру до введення пароля диска, тому цей розділ ніколи не шифрується.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Обов'язково для нового розділу</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Новий розділ</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Інший розділ (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Налаштування дисків уручну</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Спільний із Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Розмір</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Підкачка</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Скасувати всі зміни</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Використовується той самий пароль, що й для системи</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Файли запуску Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Система Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>Буде створено %n новий розділ.</numerusform>
                <numerusform>Буде створено %n нові розділи.</numerusform>
                <numerusform>Буде створено %n нових розділів.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Звідси запускаються і Windows, і Wild OS. Wild OS додає власний запис запуску й більше нічого не змінює.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows та її файли залишаться як є.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Дані Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Відновлення Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Зарезервовано Windows</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Файли запуску Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Стирає весь вміст і створює розділ наново</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Ваші файли (Home)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>для запуску з GPT на комп'ютерах із BIOS</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>підключено в %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>файлова система невідома Wild OS</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>ще не відформатовано</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>використовується, коли пам'ять заповнена</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>використовується, коли пам'ять заповнена, зашифровано</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>Зайнято %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Виберіть, для чого потрібна кожна частина диска.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Виберіть, для чого потрібен новий розділ.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Вільне місце</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Залишити як є</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Новий</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Виберіть одну частину диска для системи Wild OS.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>Розмір у ГБ</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>Призначення: %1</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Для системи Wild OS бажано %1. Так теж працюватиме, але місце може закінчитися.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Нічого не буде стерто, буде створено %n новий розділ.</numerusform>
                <numerusform>Нічого не буде стерто, буде створено %n нові розділи.</numerusform>
                <numerusform>Нічого не буде стерто, буде створено %n нових розділів.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Нічого не буде стерто.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows та її файли. Щоб звільнити місце поруч, поверніться назад і виберіть «Залишити Windows і додати Wild OS» або видаліть її тут, щоб стерти.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Засобу встановлення не вдалося виконати форматування розділу %1 на диску «%2».</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Засіб встановлення запущено без прав адміністратора.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>У системі немає достатнього об'єму робочої пам'яті. Потрібно принаймні %1 ГіБ.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>На диску недостатньо місця. Потрібно принаймні %1 ГіБ.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Довідка зі встановлення</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Установлення триває близько 10 хвилин. На диску нічого не зміниться, доки ви не натиснете «Установити» на останньому кроці, тож спершу можна все переглянути.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Мова й клавіатура</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Виберіть розкладку, нанесену на ваші клавіші, і спробуйте її в полі. Це важливо для пароля диска, який вводиться до завантаження всього іншого.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Цей ПК</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Перевірка цього комп'ютера. Жовта позначка означає параметр, який треба змінити у Windows, щоб Wild OS могла працювати поруч із нею. Для заміни Windows нічого з цього не потрібно.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше налаштування</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Кілька запитань про те, як ви користуватиметеся цим комп'ютером. Усе, що ви пропустите, можна налаштувати пізніше в Параметрах.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Куди встановити</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Збережіть Windows і розділіть диск, замініть її або налаштуйте розділи самостійно.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Пароль диска</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Блокує все, коли комп'ютер вимкнено. Ключ відновлення є запасним способом увійти, якщо ви забудете пароль.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Після встановлення</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Після перезавантаження Wild OS запитає про регіон, Wi-Fi та обліковий запис і зможе перенести ваші файли з Windows.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Який варіант мені підходить?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Залишити Windows і додати Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Найкраще, якщо Windows вам ще інколи потрібна. Обидві системи залишаються на диску, і під час кожного ввімкнення ви вибираєте, яка запуститься. Windows зберігає свої файли, а місце для Wild OS береться з вільного місця Windows.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Замінити Windows на Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Найкраще, якщо Windows вам більше не потрібна. Усе на диску буде стерто, тому спершу скопіюйте свої файли на USB-диск або в хмарне сховище. Wild OS отримає весь диск.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Замінити розділ</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Найкраще, якщо ви вже створили розділ для Wild OS або хочете встановити її замість іншої системи. Ви обираєте один розділ, і стирається лише він. Усе потрібне Wild OS розміщується всередині нього.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Налаштування дисків уручну</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Для тих, хто знається на розділах: вирішіть, для чого потрібна кожна частина диска, якого вона розміру та чи буде зашифрована.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Увімкнення віртуалізації</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Програми Windows працюють у копії Windows, якій потрібна віртуалізація процесора. Це параметр у мікропрограмі комп'ютера, тобто в меню, доступному ще до запуску всього іншого. Його ввімкнення більше нічого не змінює.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Як це називається</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V або SVM Mode. Зазвичай це в розділі Advanced, CPU Configuration або Security.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Перезавантажте комп'ютер. Під час запуску натисніть клавішу, яку він показує для Setup або BIOS: часто це F2, Delete, F10 або Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Знайдіть параметр віртуалізації та встановіть для нього значення Enabled.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Збережіть зміни й вийдіть, зазвичай клавішею F10, а потім знову запустіть цю програму встановлення.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Запуск програми встановлення в режимі UEFI</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Цю програму встановлення запущено по-старому, у режимі legacy BIOS. Wild OS нормально встановиться й так, але для ігор з античитом потрібен комп'ютер, запущений сучасним способом, через UEFI, з увімкненим Secure Boot.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Перезавантажте комп'ютер із під'єднаним USB-накопичувачем. Під час запуску натисніть клавішу меню завантаження: часто це F12, F11, F8 або Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>Виберіть пункт USB-накопичувача, який починається з UEFI.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>Якщо пункту UEFI немає, відкрийте параметри мікропрограми (часто F2 або Delete), вимкніть CSM або підтримку Legacy, збережіть зміни й спробуйте ще раз.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Призупинення BitLocker у Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker шифрує диски засобами самої Windows. Доки його ввімкнено, ніщо поза Windows не може безпечно зменшити диск Windows, а саме так Wild OS звільняє місце. Призупинення діє до наступного перезавантаження Windows, після чого Windows сама знову вмикає BitLocker.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>Перш ніж почати</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Переконайтеся, що ви знаєте пароль свого облікового запису Microsoft або маєте ключ відновлення BitLocker. Windows може його запитати.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Перезавантажте комп'ютер і запустіть Windows.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Відкрийте «Параметри», потім «Конфіденційність і захист», потім «Шифрування пристрою». У деяких випусках натомість знайдіть у меню «Пуск» «Керування BitLocker».</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>Виберіть «Призупинити захист» (або вимкніть шифрування пристрою) і підтвердьте.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Перезавантажтеся з Windows одразу в цю програму встановлення й натисніть «Перевірити ще раз».</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Вимкнення швидкого запуску у Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Швидкий запуск є параметром Windows. Під час завершення роботи Windows насправді не закривається: вона зберігає свій стан на диск і залишає диск Windows у використанні. Якщо потім змінити цей диск з іншої системи, файли можуть бути втрачені або пошкоджені. Без швидкого запуску Windows запускається на кілька секунд повільніше й завершує роботу повністю.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Запустіть Windows і відкрийте «Панель керування», потім «Устаткування та звук», потім «Електроживлення».</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Ліворуч виберіть «Вибрати дії кнопок живлення».</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>Виберіть «Змінити параметри, які зараз недоступні».</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>Зніміть прапорець «Увімкнути швидкий запуск» і натисніть «Зберегти зміни».</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Завершіть роботу Windows, знову запустіть цю програму встановлення й натисніть «Перевірити ще раз».</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Повне завершення роботи Windows</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Минулого разу Windows не завершила роботу до кінця, тому її диск позначено як такий, що досі використовується. Належне завершення роботи зніме цю позначку.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Запустіть Windows і ввійдіть у систему.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Утримуйте клавішу Shift, вибираючи «Завершити роботу» в меню «Пуск».</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Знову запустіть цю програму встановлення й натисніть «Перевірити ще раз».</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Звільнення місця у Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS потребує 40 ГБ, які беруться з вільного місця на диску Windows. Те, що Windows уже займає, залишається за нею.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Запустіть Windows і відкрийте «Параметри», потім «Система», потім «Сховище».</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>Скористайтеся розділом «Рекомендації щодо очищення», очистьте кошик і перемістіть великі файли, наприклад відео, на інший диск.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>Коли звільниться щонайменше 45 ГБ, знову запустіть цю програму встановлення й натисніть «Перевірити ще раз».</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>Про пароль диска</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS шифрує свою частину диска. Без пароля диска або ключа відновлення її вміст неможливо прочитати, навіть якщо вийняти диск із комп'ютера.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Ключ відновлення</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Другий спосіб розблокувати диск. Збережіть його на USB-накопичувач або запишіть наприкінці встановлення й тримайте окремо від цього комп'ютера.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Без шифрування</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Запускається трохи швидше, але будь-хто, у кого опиниться ваш комп'ютер, зможе прочитати ваші файли.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Журнал встановлення</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Закрити</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB-диск</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Не вдалося відкрити цей диск. Спробуйте інший.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Ключ відновлення Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Він розблоковує диск комп'ютера, на який ви встановили Wild OS, якщо пароль диска буде забуто. Зберігайте його окремо від цього комп'ютера.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Не вдалося записати ключ на цей диск. Спробуйте інший.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Зберегти копію ліцензії</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Текстові файли (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Не вдалося прочитати файл ліцензії.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Не вдалося зберегти ліцензію в цьому місці. Спробуйте іншу папку або інший диск.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>Загальна публічна ліцензія GNU</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>Загальна публічна ліцензія GNU, версія 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Версія 3, 29 червня 2007 р.</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Повний текст без змін. Лише англійською мовою.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>У цій системі немає файлу ліцензії. Загальна публічна ліцензія GNU доступна за адресою gnu.org/licenses/gpl-3.0.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>Гарантії та відповідальність описано в розділах 15 і 16. Копія встановлюється разом із Wild OS.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Зберегти копію</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Закрити</translation>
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
            <translation>Місце, що залишається для %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Збираємо інформацію про систему...</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Жоден із нових розділів не можна зашифрувати. Поверніться назад і вимкніть шифрування або створіть новий системний розділ Wild OS.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Немає диска, на який можна встановити Wild OS.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Не задано пароля диска, яким його можна заблокувати.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Виведені дані:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
У результаті виконання команди не отримано виведених даних.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Неправильні параметри виклику завдання обробки.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>Аварійне завершення виконання команди &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>Не вдалося завершити виконання команди &lt;i&gt;%1&lt;/i&gt; за %2 секунд.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>Не вдалося виконати команду &lt;i&gt;%1&lt;/i&gt;.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>Виконання команди &lt;i&gt;%1&lt;/i&gt; завершено повідомленням із кодом виходу %2.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Виконання зовнішньої команди завершилося помилкою.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Не вдалося завершити виконання зовнішньої команди.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Не вдалося виконати зовнішню команду.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Виконання зовнішньої команди завершено із помилками.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Внутрішня помилка під час спроби виконати команду.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Цей диск</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Засобу встановлення не вдалося змінити розміри розділу %1 на диску «%2».</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Засобу встановлення не вдалося встановити прапорці для розділу %1.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Показати, як це зробити</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>На цьому ПК ще нічого не змінено.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Ще нічого не змінено.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Перевірка</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Перевірити ще раз</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Назад</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Установити</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Продовжити</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Перезавантажити зараз</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Закрити програму встановлення</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Замінити Windows можна й без цих змін.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Прийміть умови Microsoft, щоб налаштувати Windows одразу після встановлення.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Пізніше це можна знайти в Параметрах, у розділі «Програми Windows».</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Пізніше це можна знайти в Параметрах, у розділі «Ігри».</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Пізніше їх можна знайти в Store.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>До останнього кроку на диску нічого не зміниться.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Обліковий запис ви створите після перезавантаження.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Можна відійти й повернутися пізніше.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Щоб продовжити, збережіть ключ або запишіть його.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Почати спочатку</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Щоб продовжити, створіть новий USB-накопичувач.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Куди встановити</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Установлення</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Установлення Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Допомога з вибором</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Отримати допомогу</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Відомості для налагодження</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Закрити програму встановлення</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше налаштування</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Програми Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Ігри</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Програми</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Запитання</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Мова й клавіатура</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Умови</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Цей ПК</translation>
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
            <translation>Windows використовує BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Швидкий запуск Windows увімкнено</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Безпечне завантаження ввімкнено</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Робота від акумулятора</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Під'єднайте комп'ютер до мережі живлення перед установленням. Якщо акумулятор розрядиться на півдорозі, Wild OS не запуститься.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Під'єднано до живлення</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows не завершила роботу повністю</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Достатньо місця</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>У Windows (C:) вільно %1 ГБ. Wild OS потребує 40 ГБ.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Безпечне завантаження вимкнено</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS працює в будь-якому разі. Нічого змінювати не потрібно.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS установлюється й так. Нічого змінювати не потрібно.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Диск Windows (C:) майже заповнений</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>У Windows вільно %1 ГБ. З них Wild OS потребує 40 ГБ, щоб розміститися поруч із Windows.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>На вашому диску обсягом %1 ГБ достатньо місця. Wild OS потребує 40 ГБ.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Недостатньо місця</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS потребує диска обсягом щонайменше 40 ГБ. Найбільший диск тут має обсяг %1 ГБ.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Власне шифрування дисків Windows. Призупиніть його у Windows, щоб її диск можна було зменшити.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Залишає Windows у напівсні, через що можуть пошкодитися файли, відкриті з іншої системи.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS із цим працює, тому не вимикайте.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Не від'єднуйте комп'ютер від живлення до кінця встановлення.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Диск Windows досі позначено як використовуваний, тому зменшити його поки не можна. Спершу повністю завершіть роботу Windows.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Цей комп'ютер запускається в застарілому режимі BIOS</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Цей USB-накопичувач пошкоджено</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Деякі файли на ньому не читаються, тож встановлення завершилося б помилкою. Завантажте Wild OS ще раз і створіть новий накопичувач.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Захистіть свої файли</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Пароль диска</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Закороткий</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Слабкий</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Задовільний</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>Добрий</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Надійний</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Введіть його ще раз</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Паролі збігаються</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Паролі поки не збігаються</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Створити ключ відновлення</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS захищає свою частину диска паролем, який ви вводите під час кожного запуску комп'ютера.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Зашифрувати цей диск</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Рекомендовано. Без пароля ніхто не зможе прочитати те, що на ньому зберігається.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Будь-хто, у кого опиниться цей комп'ютер або хто вийме з нього диск, зможе прочитати ваші файли.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>Використайте принаймні 8 символів.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Запасний спосіб увійти, якщо ви забудете пароль. Ключ ви збережете або запишете наприкінці.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Якщо ви втратите і пароль, і ключ відновлення, ніхто не зможе повернути ваші файли, навіть ми.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Якщо ви втратите пароль, ніхто не зможе повернути ваші файли, навіть ми.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Увімкнути шифрування пізніше без повторного встановлення не можна.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS установлено</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Ваш ключ відновлення</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>Зберегти на USB-накопичувач</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Ключ записано</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Шукати знову</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Не вдалося додати ключ відновлення, тому диск розблоковує лише пароль диска.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Установлення не завершено</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>І ще одне перед перезавантаженням. Зберігайте цей ключ окремо від цього комп'ютера.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Перезавантажте комп'ютер. Далі ви створите обліковий запис і під'єднаєтеся до Wi-Fi.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>Вийміть USB-накопичувач і перезавантажте комп'ютер. Далі ви створите обліковий запис, під'єднаєтеся до Wi-Fi та перенесете свої файли.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>Вийміть USB-накопичувач і перезавантажте комп'ютер. Далі ви створите обліковий запис і під'єднаєтеся до Wi-Fi.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Він розблокує диск, якщо ви забудете пароль. Ключ показується лише один раз, зараз.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, під'єднано</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Зберегти сюди</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB-накопичувач не знайдено</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Під'єднайте інший USB-накопичувач, не той, на якому міститься Wild OS, і натисніть «Шукати знову».</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Ви записали ключ відновлення.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Ключ відновлення збережено на USB-накопичувач.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Під час запуску комп'ютера в меню можна вибрати Wild OS або Windows.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Під час запуску комп'ютера в меню можна вибрати Wild OS або іншу систему.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Встановлення зупинилося під час підготовки диска. До меню запуску нічого не додано.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Встановлення зупинилося під час захисту диска вашим паролем. До меню запуску нічого не додано.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Встановлення зупинилося під час копіювання системних файлів. До меню запуску нічого не додано.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Встановлення зупинилося під час застосування вашого вибору. До меню запуску нічого не додано.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Встановлення зупинилося під час налаштування меню запуску.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Що пішло не так</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Що можна зробити</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Скористайтеся іншим USB-портом або створіть накопичувач заново на іншому комп'ютері, а потім почніть спочатку.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Почніть спочатку. Якщо встановлення зупиниться в тому самому місці, зверніться по допомогу на wildos.io і надішліть журнал.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Усі відомості</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Збережено як installation.log у домашній папці цього сеансу.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>У журналі крок за кроком записано, що робила програма встановлення.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Відкрити журнал</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Ліцензію не прийнято</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS установлюється лише після того, як установлено прапорець на першій сторінці. На цьому комп'ютері нічого не змінено.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Не вдалося додати ключ відновлення</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Програма встановлення втратила пароль диска або ключ відновлення, перш ніж змогла додати ключ.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Програма встановлення не знайшла зашифрованого розділу, до якого треба додати ключ.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>Програмі cryptsetup не вдалося додати його до {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Установити Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Програма встановлення системи</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Установити Wild OS на цей комп'ютер</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>установити;встановлення;інсталятор;calamares;налаштування;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Пошук розкладок</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>Немає розкладки, що відповідає «%1»</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Виберіть мову й клавіатуру</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS використовуватиме їх відтепер і після встановлення.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Мова</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Пошук мов</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>Немає мови, що відповідає «%1»</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Клавіатура</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Перевірте клавіші</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Введіть кілька літер і символів, наприклад %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Пароль диска вводиться з цієї клавіатури, тому перевірте символи, які в ньому використовуєте.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Вільне ПЗ без гарантій</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Користуйтеся, копіюйте, змінюйте й діліться</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Надається як є, без гарантій</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Ніхто не обіцяє, що Wild OS працюватиме на цьому ПК, підійде для певного завдання або не матиме помилок.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Творці не несуть відповідальності</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Зробіть резервну копію, перш ніж продовжити</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Установлення змінює ваш диск. Спершу скопіюйте в надійне місце все, що вам не можна втратити.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Прочитати повний текст ліцензії</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS безкоштовна, і її вихідний код відкритий. Ось що це означає, перш ніж ви її встановите.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>Поширюється за ліцензією GNU General Public License версії 3 або новішої. Без оплати й без облікового запису.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Якщо буде втрачено файли чи результати роботи або комп'ютер не запуститься, проєкт і його учасники не несуть відповідальності в межах, дозволених законом.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Я приймаю, що Wild OS надається без гарантій і що я встановлюю її на власний ризик.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Інше ПЗ має власні умови: Brave, драйвери обладнання та все, що ви додасте зі Store. Для програм Windows потрібні ваша власна ліцензія Windows і згода з умовами Microsoft.</translation>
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
            <translation>Пошта й Календар</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Нотатки</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Ваше налаштування</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Програми Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Ігри</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Програми</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Справжня копія Windows непомітно працює у фоновому режимі. Її програми з'являються в меню «Пуск», як і будь-які інші.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Виберіть, звідки ваші ігри. Wild OS встановить ці магазини й увімкне все, що їм потрібно.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Хочете запускати програми Windows?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>На цьому комп'ютері %1 ГБ пам'яті, а потрібно 8 ГБ, тому ввімкнути це тут не можна.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Хочете грати в ігри?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Підготує цей комп'ютер для Steam. Більшість ігор для Windows працюють тут без Windows.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Вибрати самостійно</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Який браузер ви хочете?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Як має працювати Wild OS?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Усі можливості</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Скло, анімація та віджети, налаштовані на швидкість. Найкраще за наявності 8 ГБ пам'яті або більше.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Економія пам'яті</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Менше процесів у фоновому режимі та стискання невикористовуваної пам'яті. Найкраще для старіших комп'ютерів.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Чи впорається цей комп'ютер?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Пам'ять</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>На цьому комп'ютері %1 ГБ. Потрібно 8 ГБ.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Віртуалізація</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Увімкнено.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Вимкнено в мікропрограмі цього комп'ютера. Спершу її потрібно ввімкнути, це займе хвилину.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Ліцензія Windows</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Цей комп'ютер постачався з Windows 11 Pro, тому використовується його власна ліцензія. Купувати нічого не потрібно.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Цей комп'ютер постачався з Windows Home. Під час налаштування знадобиться ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Цей комп'ютер постачався з ліцензією Windows, тому використовується вона. Якщо це ліцензія Windows Home, під час налаштування знадобиться ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Ваш вибір</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Скільки пам'яті може займати Windows</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Лише поки відкрито програму Windows</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 ГБ</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Коли налаштувати</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Близько 35 хвилин у фоновому режимі. У цей час комп'ютером можна користуватися</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Одразу після встановлення</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Запущу пізніше</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>Я приймаю ліцензійні умови Microsoft для %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>Найбільший магазин. Більшість ігор для Windows із нього працюють тут без змін.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games і GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Обидва в одному місці, у програмі Heroic.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Сучасний запуск</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Запуск по-старому</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Цю програму встановлення запущено в режимі UEFI.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Безпечне завантаження</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Вимкнено. Після встановлення Wild OS крок за кроком допоможе це ввімкнути.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Мікросхема безпеки</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>На цьому комп'ютері є мікросхема TPM 2.0.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Для цих ігор потрібна мікросхема TPM 2.0, а на цьому комп'ютері її немає.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Ні</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Так</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Документи</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Електронні таблиці</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Презентації</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>Пошта, події, люди й завдання</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Швидкі нотатки та списки</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>П'ять запитань. Будь-яку відповідь можна пізніше змінити в Параметрах.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>Вимкніть усе, що вам не потрібно. Усе це залишиться в Store.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Наприклад, Microsoft Office. У фоновому режимі працює справжня копія Windows. Потрібно 45 ГБ на диску та ліцензія Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Чи потрібні вам офісні програми Wild OS?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Пошта й Календар, а також Нотатки. Музика, Відео, PDF і Захоплення встановлюються в будь-якому разі.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Усе</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Немає</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave уже вбудовано, він блокує рекламу й трекери.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 встановиться під час першого входу й стане браузером за замовчуванням.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>На цьому комп'ютері не знайдено. Під час налаштування потрібно буде ввести ключ Windows 11 Pro.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Прочитати умови Microsoft</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Онлайн-ігри з античитом</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Деякі запускаються лише на комп'ютері, який може довести, що в нього не втручалися. Цей параметр підготує до них комп'ютер.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Чи підходить цей комп'ютер для античиту?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>У застарілому режимі античит працювати не може. Спершу перезапустіть програму встановлення в режимі UEFI.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Підтримка 32-розрядних програм, потрібна Steam і багатьом іграм, вмикається автоматично.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Підготовка диска</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Підготовка диска</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Шифрування</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Захист диска вашим паролем</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Системні файли</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Копіювання системних файлів</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Параметри</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Меню запуску</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Налаштування меню запуску</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Цей крок ще виконується. На деяких комп'ютерах він триває кілька хвилин.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Цей крок ще виконується, уже %n хвилину. На деяких комп'ютерах він триває кілька хвилин.</numerusform>
                <numerusform>Цей крок ще виконується, уже %n хвилини. На деяких комп'ютерах він триває кілька хвилин.</numerusform>
                <numerusform>Цей крок ще виконується, уже %n хвилин. На деяких комп'ютерах він триває кілька хвилин.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Установлення Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Це триватиме близько 10 хвилин. Можна залишити комп'ютер працювати й повернутися пізніше.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Завершення</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Обчислення часу, що залишився</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Залишилося близько хвилини</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Залишилося близько %n хвилини</numerusform>
                <numerusform>Залишилося близько %n хвилин</numerusform>
                <numerusform>Залишилося близько %n хвилин</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Перебіг установлення</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Вимк.</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Готово</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Зараз</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Наприкінці</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Далі</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Застосування мови, клавіатури та вашого вибору</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Усе починається тут</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Натисніть клавішу Windows і почніть вводити текст. «Пуск» знайде програми, файли й параметри на цьому комп'ютері, і ніщо з введеного його не залишить.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Вбудовані пошта й календар</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>Додайте облікові записи пошти один раз, і всі повідомлення, події та люди будуть в одному місці.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Відкривайте свої файли</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write і Slides відкривають і зберігають файли Excel, Word і PowerPoint.</translation>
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
            <translation>Усе готово до встановлення</translation>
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
            <translation>Де</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Інша система</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Буде стерто</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Нічого</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Усе на цьому диску</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Змінити</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Античит</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Програми Windows</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 та офісні програми (%2 з 5)</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>У комплекті</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Після входу</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, налаштування у фоновому режимі</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Більше нічого налаштовувати не потрібно</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Це останній крок, перш ніж на диску щось зміниться.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, без офісних програм</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 та всі офісні програми</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, економія пам'яті</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, усі можливості</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Поруч із Windows, яка зменшиться до %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Поруч з іншою системою, яка зменшиться до %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Замість: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Замість Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Увесь диск</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Налаштовані вами розділи</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, зашифровано</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Включно з Windows і всіма її файлами та програмами.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Включно з іншою системою та всіма її файлами.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Мова</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, клавіатура %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Триватиме близько 10 хвилин. Не від'єднуйте комп'ютер від живлення.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Перевірка цього комп'ютера.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS не можна встановити на цей комп'ютер</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Цей ПК</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Щоб Wild OS могла працювати поруч із Windows, у Windows треба змінити один параметр. Для заміни Windows нічого змінювати не потрібно.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Щоб Wild OS могла працювати поруч із Windows, у Windows треба змінити два параметри. Для заміни Windows нічого змінювати не потрібно.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Щоб Wild OS могла працювати поруч із Windows, у Windows треба змінити три параметри. Для заміни Windows нічого змінювати не потрібно.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Дещо потребує вашої уваги.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Усе готово для Wild OS.</translation>
        </message>
    </context>
</TS>
