<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="th">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>ปิดตัวติดตั้งหรือไม่</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>สิ่งที่คุณเลือกไว้ที่นี่จะไม่ถูกเก็บไว้ และดิสก์ของคุณจะยังคงเหมือนเดิม</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>ข้อผิดพลาด</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>การติดตั้งล้มเหลว</translation>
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
            <translation>มี %1 ติดตั้งอยู่บนดิสก์นี้แล้ว การติดตั้งอีกครั้งจะแทนที่ระบบเดิมนั้นและทุกอย่างที่เหลือบนดิสก์</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>ติดตั้งบูตโหลดเดอร์บน:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>พาร์ติชันเริ่มต้นระบบ:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>ไม่มีสวอป</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>แทนที่ %1 ด้วย %2</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>แทนที่พาร์ติชัน</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>ดิสก์ (&amp;D)</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>ไฟล์สลับ</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>อุปกรณ์จัดเก็บข้อมูลนี้มีระบบปฏิบัติการอยู่แล้ว แต่ตารางพาร์ติชัน &lt;strong&gt;%1&lt;/strong&gt; ต่างจากที่ต้องใช้คือ &lt;strong&gt;%2&lt;/strong&gt;&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;เซสชันสดกำลังใช้บางส่วนของดิสก์นี้อยู่ Wild OS จึงเปลี่ยนแปลงไม่ได้ เลือกดิสก์อื่น&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;ดิสก์นี้เป็นส่วนหนึ่งของชุด RAID ที่ไม่ได้ทำงานอยู่ Wild OS จึงเปลี่ยนแปลงไม่ได้ เลือกดิสก์อื่น&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>เราพบ %1 บนคอมพิวเตอร์เครื่องนี้ แต่ไม่สามารถแบ่งพื้นที่ให้ %2 ข้างๆ กันได้ อาจมีพื้นที่ว่างไม่พอ หรือถูกล็อกด้วย BitLocker</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>เราพบระบบอื่นๆ บนคอมพิวเตอร์เครื่องนี้ แต่ไม่สามารถแบ่งพื้นที่ให้ %1 ข้างๆ กันได้</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>จะติดตั้ง %1 ไว้ที่ใด</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>ระบบอื่น</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 และโปรแกรม Windows ต้องใช้ %2 ให้พื้นที่ %1 เพิ่ม หรือปิดโปรแกรม Windows ใน “การตั้งค่าของคุณ”</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 และไฟล์ทั้งหมดในนั้นจะถูกลบ</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 และไฟล์ %2 ในนั้นจะถูกลบ</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 ได้ %2 สำหรับตัวระบบและโปรแกรม Windows และ %3 สำหรับไฟล์ของคุณ</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 ได้ %2 สำหรับตัวระบบ และ %3 สำหรับไฟล์ของคุณ</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1 ใช้ทั้งดิสก์ %2 และไฟล์ทั้งหมดในระบบนั้นจะถูกลบ</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1 ใช้ทั้งดิสก์ ระบบอื่นๆ และไฟล์ทั้งหมดในระบบเหล่านั้นจะถูกลบ</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 เก็บพื้นที่ไว้ %2 และตอนนี้ใช้อยู่ %3</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 ต้องใช้ %2 ให้พื้นที่เพิ่ม</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>เลือกพาร์ติชันและกำหนดว่าแต่ละพาร์ติชันใช้ทำอะไร สำหรับผู้ใช้ที่มีประสบการณ์</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>คัดลอกสิ่งที่ต้องการเก็บไว้ก่อน</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>ทุกอย่างบนดิสก์จะถูกลบ รวมถึง %1 ที่มีอยู่แล้วและไฟล์ของคุณ</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>ทุกอย่างบนดิสก์จะถูกลบ</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>ทุกอย่างบนดิสก์นี้จะถูกลบ รวมถึง %1 กับไฟล์และโปรแกรมทั้งหมดในนั้น คัดลอกสิ่งที่ต้องการเก็บไว้ก่อน</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>ทุกอย่างบนดิสก์นี้จะถูกลบ รวมถึง %1 กับไฟล์และโปรแกรมขนาด %2 ในนั้น คัดลอกสิ่งที่ต้องการเก็บไว้ก่อน</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>ทุกอย่างบนดิสก์นี้จะถูกลบ</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>ทุกอย่างบนดิสก์นี้จะถูกลบ คัดลอกสิ่งที่ต้องการเก็บไว้ก่อน</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>แบ่งครึ่งเท่ากัน</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>จะให้พื้นที่ %1 เท่าใด</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>กำลังใช้งานอยู่ นำออกในแอปไฟล์ แล้วเริ่มตัวติดตั้งใหม่</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>เป็นส่วนหนึ่งของวอลุ่มที่ใหญ่กว่า</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>เก็บ %1 ไว้และเพิ่ม %2</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>เก็บระบบอื่นๆ ไว้และเพิ่ม %1</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>ใช้ไม่ได้จนกว่า Windows จะมีพื้นที่ว่าง 40 GB ดูที่ “พีซีเครื่องนี้”</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>ใช้ไม่ได้จนกว่าจะเปลี่ยนการตั้งค่า Windows ที่ระบุใน “พีซีเครื่องนี้”</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>ไม่มีอะไรอื่นบนดิสก์นี้ถูกลบ</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>ไม่มีอะไรถูกลบ</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>แนะนำ, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ตั้งค่าดิสก์ด้วยตัวเอง</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>น้อยที่สุด, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>ระบบบนดิสก์นี้เริ่มทำงานจากพาร์ติชันนี้</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>รายการเหล่านี้แทนที่ไม่ได้</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>พีซีเครื่องนี้มีดิสก์ขนาด %1 หนึ่งตัวซึ่งมี %2 อยู่</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>พีซีเครื่องนี้มีดิสก์ขนาด %1 หนึ่งตัวซึ่งไม่มีระบบอื่นอยู่</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>พีซีเครื่องนี้มีดิสก์ขนาด %1 หนึ่งตัวซึ่งมีระบบอื่นๆ อยู่</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>นี่คือดิสก์ขนาด %1 ซึ่งมี %2 อยู่</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>นี่คือดิสก์ขนาด %1 ซึ่งไม่มีระบบอื่นอยู่</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>นี่คือดิสก์ขนาด %1 ซึ่งมีระบบอื่นๆ อยู่</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>ดิสก์แบบเก่า (MBR) นี้ไม่มีที่สำหรับพาร์ติชันเพิ่มเติมที่ %1 ต้องใช้</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>เล็กเกินไป %1 ต้องใช้ %2</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>ใช้ทั้งดิสก์</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>จะให้ %1 แทนที่พาร์ติชันใด</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>คุณเลือกพาร์ติชันเอง พาร์ติชันนั้นจะถูกลบ %1 จะเข้าไปแทนที่ และพาร์ติชันอื่นจะยังอยู่</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>คุณเลือกได้ว่าจะใช้ระบบใดทุกครั้งที่พีซีเริ่มทำงาน ไม่มีอะไรถูกลบ</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>คอมพิวเตอร์เครื่องนี้ไม่ตรงตามข้อกำหนดขั้นต่ำสำหรับการติดตั้ง %1&lt;br/&gt;ดำเนินการติดตั้งต่อไม่ได้</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>ตัวติดตั้งไม่สามารถสร้างพาร์ติชันบนดิสก์ '%1'</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>ตัวติดตั้งไม่สามารถสร้างตารางพาร์ติชันบน %1</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>ตัวติดตั้งไม่สามารถลบพาร์ติชัน %1</translation>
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
            <translation>%1, เข้ารหัส</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;ไม่มีที่สำหรับพาร์ติชันเริ่มต้นระบบ&lt;/b&gt; ดิสก์นี้มีพาร์ติชันหลักสี่พาร์ติชันแล้ว ลบออกหนึ่งพาร์ติชัน หรือใช้พาร์ติชันที่อยู่ภายในพาร์ติชันส่วนขยาย</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;จะลบ: %1&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>เพิ่มพาร์ติชัน</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>พื้นที่เริ่มต้นระบบ BIOS</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>เลือกการใช้งาน</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>ลบ</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>ไม่ใช้</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>ไฟล์เริ่มต้นระบบ EFI</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>ระบบ EFI</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>เข้ารหัส</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>ลบและฟอร์แมต</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>สร้างพร้อมกับพาร์ติชันระบบ Wild OS บนคอมพิวเตอร์ BIOS เครื่องนี้ โปรแกรมเริ่มต้นระบบเก็บส่วนหนึ่งของตัวเองไว้ที่นี่</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>สร้างพร้อมกับพาร์ติชันระบบ Wild OS เก็บสิ่งที่คอมพิวเตอร์ต้องใช้ก่อนพิมพ์รหัสผ่านดิสก์ จึงไม่มีวันถูกเข้ารหัส</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>จำเป็นสำหรับพาร์ติชันใหม่</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>พาร์ติชันใหม่</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>พาร์ติชันอื่น (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ตั้งค่าดิสก์ด้วยตัวเอง</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>ใช้ร่วมกับ Windows</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>ขนาด</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>สวอป</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>เลิกทำการเปลี่ยนแปลงทั้งหมด</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>ใช้รหัสผ่านเดียวกับระบบ</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>ไฟล์เริ่มต้นระบบ Wild OS</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>ระบบ Wild OS</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>จะสร้างพาร์ติชันใหม่ %n พาร์ติชัน</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>ทั้ง Windows และ Wild OS เริ่มต้นจากที่นี่ Wild OS เพิ่มรายการเริ่มต้นระบบของตัวเองและไม่เปลี่ยนแปลงอย่างอื่น</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows และไฟล์ของ Windows จะยังคงเหมือนเดิม</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>ข้อมูล Windows</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>การกู้คืน Windows</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>ส่วนที่ Windows สงวนไว้</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>ไฟล์เริ่มต้นระบบ Windows</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>ลบสิ่งที่อยู่ข้างในและเริ่มใหม่ทั้งหมด</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>ไฟล์ของคุณ (โฟลเดอร์หลัก)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>สำหรับเริ่มระบบจาก GPT บนคอมพิวเตอร์ BIOS</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>เมานต์ที่ %1</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>ไม่มีระบบไฟล์ที่ Wild OS รู้จัก</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>ยังไม่ได้ฟอร์แมต</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>ใช้เมื่อหน่วยความจำเต็ม</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>ใช้เมื่อหน่วยความจำเต็ม, เข้ารหัส</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>ใช้ไป %1</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>เลือกว่าจะใช้แต่ละส่วนของดิสก์ทำอะไร</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>เลือกว่าจะใช้พาร์ติชันใหม่ทำอะไร</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>พื้นที่ว่าง</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>คงไว้ตามเดิม</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>ใหม่</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>เลือกส่วนหนึ่งของดิสก์สำหรับระบบ Wild OS</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>ขนาดเป็น GB</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>ใช้ %1 สำหรับ</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS ต้องการ %1 สำหรับระบบ ขนาดนี้ใช้ได้ แต่อาจเต็ม</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>จะไม่ลบอะไร และจะสร้างพาร์ติชันใหม่ %n พาร์ติชัน</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>จะไม่ลบอะไร</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows และไฟล์ของ Windows หากต้องการแบ่งพื้นที่ข้างๆ กัน ให้ย้อนกลับไปเลือก “เก็บ Windows ไว้และเพิ่ม Wild OS” หรือลบพาร์ติชันนี้ที่นี่เพื่อลบ Windows ทิ้ง</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>ตัวติดตั้งไม่สามารถฟอร์แมตพาร์ติชัน %1 บนดิสก์ '%2'</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>ตัวติดตั้งไม่ได้ทำงานด้วยสิทธิ์ผู้ดูแลระบบ</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>ระบบมีหน่วยความจำไม่เพียงพอ ต้องใช้อย่างน้อย %1 GiB</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>พื้นที่ไดรฟ์ไม่เพียงพอ ต้องใช้อย่างน้อย %1 GiB</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>ความช่วยเหลือในการติดตั้ง</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>การติดตั้งใช้เวลาประมาณ 10 นาที จะไม่มีอะไรบนดิสก์ของคุณเปลี่ยนแปลงจนกว่าคุณจะกด “ติดตั้ง” ในขั้นตอนสุดท้าย คุณจึงดูให้ทั่วก่อนได้</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>ภาษาและแป้นพิมพ์</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>เลือกเค้าโครงที่ตรงกับที่พิมพ์อยู่บนปุ่มแล้วลองพิมพ์ในช่อง เรื่องนี้สำคัญต่อรหัสผ่านดิสก์ ซึ่งคุณต้องพิมพ์ก่อนที่อย่างอื่นจะโหลด</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>พีซีเครื่องนี้</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>ตรวจสอบคอมพิวเตอร์เครื่องนี้ เครื่องหมายสีเหลืองอำพันคือการตั้งค่าที่ต้องเปลี่ยนใน Windows ก่อนที่ Wild OS จะอยู่ข้าง Windows ได้ หากแทนที่ Windows ไม่ต้องเปลี่ยนเลย</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>การตั้งค่าของคุณ</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>คำถามสั้นๆ เกี่ยวกับวิธีที่คุณจะใช้พีซีเครื่องนี้ สิ่งที่ข้ามไปตั้งค่าภายหลังได้ในการตั้งค่า</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>ตำแหน่งที่จะติดตั้ง</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>เก็บ Windows ไว้และแบ่งดิสก์กัน แทนที่ Windows หรือตั้งค่าพาร์ติชันด้วยตัวเอง</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>รหัสผ่านดิสก์</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>ล็อกทุกอย่างเมื่อปิดคอมพิวเตอร์ คีย์การกู้คืนเป็นวิธีสำรองในการเข้าใช้ เผื่อคุณลืมรหัสผ่าน</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>หลังการติดตั้ง</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>เมื่อคอมพิวเตอร์เริ่มระบบใหม่ Wild OS จะถามภูมิภาค Wi-Fi และบัญชีของคุณ และนำไฟล์จาก Windows มาให้ได้</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>แบบไหนเหมาะกับฉัน</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>เก็บ Windows ไว้และเพิ่ม Wild OS</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>ดีที่สุดหากคุณยังต้องใช้ Windows เป็นครั้งคราว ทั้งสองระบบจะอยู่บนดิสก์ และคุณเลือกได้ว่าจะเริ่มระบบใดทุกครั้งที่เปิดเครื่อง Windows จะเก็บไฟล์ของตนไว้ และพื้นที่ที่คุณให้ Wild OS มาจากพื้นที่ว่างของ Windows</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>แทนที่ Windows ด้วย Wild OS</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>ดีที่สุดหากคุณเลิกใช้ Windows แล้ว ทุกอย่างบนดิสก์จะถูกลบ ดังนั้นให้คัดลอกไฟล์ไปยังไดรฟ์ USB หรือที่เก็บข้อมูลออนไลน์ก่อน Wild OS จะได้ใช้ทั้งดิสก์</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>แทนที่พาร์ติชัน</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>เหมาะที่สุดหากคุณสร้างพาร์ติชันสำหรับ Wild OS ไว้แล้ว หรือต้องการใช้แทนระบบอื่น คุณเลือกหนึ่งพาร์ติชันและจะลบเฉพาะพาร์ติชันนั้น ทุกอย่างที่ Wild OS ต้องใช้จะอยู่ข้างใน</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>ตั้งค่าดิสก์ด้วยตัวเอง</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>สำหรับผู้ที่รู้จักพาร์ติชัน กำหนดได้ว่าแต่ละส่วนของดิสก์ใช้ทำอะไร มีขนาดเท่าใด และเข้ารหัสหรือไม่</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>การเปิดเวอร์ชวลไลเซชัน</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>โปรแกรม Windows ทำงานใน Windows อีกชุดหนึ่ง ซึ่งต้องใช้เวอร์ชวลไลเซชันของโปรเซสเซอร์ นี่คือการตั้งค่าในเฟิร์มแวร์ของพีซี ซึ่งเป็นเมนูที่แสดงก่อนที่สิ่งอื่นจะเริ่มทำงาน การเปิดใช้ไม่เปลี่ยนแปลงอย่างอื่น</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>ชื่อที่ใช้เรียก</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V หรือ SVM Mode มักอยู่ใน Advanced, CPU Configuration หรือ Security</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>เริ่มระบบคอมพิวเตอร์ใหม่ ขณะเครื่องเริ่ม ให้กดปุ่มที่แสดงสำหรับ Setup หรือ BIOS มักเป็น F2, Delete, F10 หรือ Esc</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>หาการตั้งค่าเวอร์ชวลไลเซชันแล้วตั้งเป็น Enabled (เปิดใช้งาน)</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>บันทึกแล้วออก มักใช้ปุ่ม F10 แล้วเริ่มตัวติดตั้งนี้อีกครั้ง</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>การเริ่มตัวติดตั้งในโหมด UEFI</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>ตัวติดตั้งนี้เริ่มด้วยวิธีเก่า คือโหมด BIOS แบบเดิม Wild OS ติดตั้งแบบนี้ได้ตามปกติ แต่เกมที่มีระบบป้องกันการโกงต้องใช้พีซีที่เริ่มด้วยวิธีใหม่ คือ UEFI พร้อม Secure Boot</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>เริ่มระบบคอมพิวเตอร์ใหม่โดยเสียบแฟลชไดรฟ์ USB ไว้ ขณะเครื่องเริ่ม ให้กดปุ่มเข้าเมนูบูต มักเป็น F12, F11, F8 หรือ Esc</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>เลือกรายการของแฟลชไดรฟ์ USB ที่ขึ้นต้นด้วย UEFI</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>หากไม่มีรายการ UEFI ให้เปิดการตั้งค่าเฟิร์มแวร์ (มักเป็น F2 หรือ Delete) ปิดการรองรับ CSM หรือ Legacy บันทึก แล้วลองอีกครั้ง</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>การหยุด BitLocker ชั่วคราวใน Windows</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker คือการเข้ารหัสไดรฟ์ของ Windows เอง ขณะที่เปิดอยู่ จะไม่มีสิ่งใดนอก Windows ที่ย่อขนาดไดรฟ์ Windows ได้อย่างปลอดภัย ซึ่งเป็นวิธีที่ Wild OS ใช้แบ่งพื้นที่ การระงับจะมีผลจนกว่า Windows จะเริ่มระบบใหม่ครั้งถัดไป จากนั้น Windows จะเปิดกลับมาเอง</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>ก่อนที่คุณจะเริ่ม</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>ตรวจสอบให้แน่ใจว่าคุณรู้รหัสผ่านบัญชี Microsoft หรือมีคีย์การกู้คืน BitLocker เพราะ Windows อาจถามหา</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>เริ่มระบบคอมพิวเตอร์ใหม่แล้วเข้าสู่ Windows</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>เปิด “การตั้งค่า” แล้วไปที่ “ความเป็นส่วนตัวและความปลอดภัย” จากนั้นไปที่ “การเข้ารหัสอุปกรณ์” ในบางรุ่น ให้ค้นหา “จัดการ BitLocker” ในเมนูเริ่มแทน</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>เลือก “ระงับการป้องกัน” (หรือปิด “การเข้ารหัสอุปกรณ์”) แล้วยืนยัน</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>เริ่มระบบใหม่จาก Windows กลับเข้าตัวติดตั้งนี้โดยตรง แล้วกด “ตรวจสอบอีกครั้ง”</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>การปิดการเริ่มต้นระบบอย่างรวดเร็วใน Windows</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>การเริ่มต้นระบบอย่างรวดเร็วเป็นการตั้งค่าของ Windows เมื่อคุณปิดเครื่อง Windows ไม่ได้ปิดจริง แต่บันทึกสถานะของตัวเองลงดิสก์และปล่อยให้ไดรฟ์ Windows ยังถูกใช้งานอยู่ การเปลี่ยนแปลงไดรฟ์นั้นจากระบบอื่นจึงอาจทำให้ไฟล์สูญหายหรือเสียหายได้ เมื่อปิดการเริ่มต้นระบบอย่างรวดเร็ว Windows จะเริ่มช้าลงไม่กี่วินาทีและปิดเครื่องอย่างถูกต้อง</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>เริ่ม Windows แล้วเปิด “แผงควบคุม” จากนั้นไปที่ “ฮาร์ดแวร์และเสียง” แล้วไปที่ “ตัวเลือกการใช้พลังงาน”</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>เลือก “เลือกการทำงานของปุ่มเปิด/ปิดเครื่อง” ทางด้านซ้าย</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>เลือก “เปลี่ยนการตั้งค่าที่ไม่พร้อมใช้งานในขณะนี้”</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>ยกเลิกการเลือก “เปิดการเริ่มต้นระบบอย่างรวดเร็ว” แล้วกด “บันทึกการเปลี่ยนแปลง”</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>ปิดเครื่องจาก Windows เริ่มตัวติดตั้งนี้อีกครั้ง แล้วกด “ตรวจสอบอีกครั้ง”</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>การปิด Windows อย่างสมบูรณ์</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>ครั้งล่าสุด Windows ปิดเครื่องไม่เสร็จ ไดรฟ์ของ Windows จึงถูกทำเครื่องหมายว่ายังใช้งานอยู่ การปิดเครื่องอย่างถูกต้องจะล้างเครื่องหมายนั้น</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>เริ่ม Windows แล้วลงชื่อเข้าใช้</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>กดปุ่ม Shift ค้างไว้ขณะเลือก “ปิดเครื่อง” ในเมนูเริ่ม</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>เริ่มตัวติดตั้งนี้อีกครั้ง แล้วกด “ตรวจสอบอีกครั้ง”</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>การเพิ่มพื้นที่ว่างใน Windows</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS ต้องใช้ 40 GB ซึ่งนำมาจากพื้นที่ว่างบนไดรฟ์ Windows โดย Windows จะเก็บส่วนที่ใช้อยู่แล้วไว้</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>เริ่ม Windows แล้วเปิด “การตั้งค่า” จากนั้นไปที่ “ระบบ” แล้วไปที่ “ที่เก็บข้อมูล”</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>ใช้ “คำแนะนำในการล้างข้อมูล” ล้างถังรีไซเคิล และย้ายไฟล์ขนาดใหญ่ เช่น วิดีโอ ไปยังไดรฟ์อื่น</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>เมื่อมีพื้นที่ว่างอย่างน้อย 45 GB ให้เริ่มตัวติดตั้งนี้อีกครั้ง แล้วกด “ตรวจสอบอีกครั้ง”</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>เกี่ยวกับรหัสผ่านดิสก์</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS จะเข้ารหัสส่วนของตนบนดิสก์ หากไม่มีรหัสผ่านดิสก์หรือคีย์การกู้คืน จะอ่านสิ่งที่อยู่ในนั้นไม่ได้ แม้แต่ผู้ที่ถอดดิสก์ออกไปก็ตาม</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>คีย์การกู้คืน</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>วิธีที่สองในการปลดล็อกดิสก์ บันทึกลงแฟลชไดรฟ์ USB หรือจดไว้เมื่อติดตั้งเสร็จ และเก็บให้ห่างจากคอมพิวเตอร์เครื่องนี้</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>หากไม่เข้ารหัส</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>เริ่มเครื่องเร็วขึ้นเล็กน้อย แต่ใครก็ตามที่มีคอมพิวเตอร์ของคุณจะอ่านไฟล์ของคุณได้</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>บันทึกของตัวติดตั้ง</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>ปิด</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>ไดรฟ์ USB</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>เปิดไดรฟ์นั้นไม่ได้ ลองใช้ไดรฟ์อื่น</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>คีย์การกู้คืน Wild OS</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>คีย์นี้ใช้ปลดล็อกดิสก์ของคอมพิวเตอร์ที่คุณติดตั้ง Wild OS หากลืมรหัสผ่านดิสก์ เก็บไว้ในที่อื่นที่ไม่ใช่คอมพิวเตอร์เครื่องนั้น</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>เขียนคีย์ลงในไดรฟ์นั้นไม่ได้ ลองใช้ไดรฟ์อื่น</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>บันทึกสำเนาสัญญาอนุญาต</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>ไฟล์ข้อความ (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>อ่านไฟล์สัญญาอนุญาตไม่ได้</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>บันทึกสัญญาอนุญาตไว้ที่นั่นไม่ได้ ลองใช้โฟลเดอร์หรือไดรฟ์อื่น</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>สัญญาอนุญาตสาธารณะทั่วไปของ GNU</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>สัญญาอนุญาตสาธารณะทั่วไปของ GNU รุ่นที่ 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>รุ่นที่ 3, 29 มิถุนายน 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>ข้อความฉบับเต็มที่ไม่มีการแก้ไข มีเฉพาะภาษาอังกฤษ</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>ไม่พบไฟล์สัญญาอนุญาตในระบบนี้ ดูสัญญาอนุญาตสาธารณะทั่วไปของ GNU ได้ที่ gnu.org/licenses/gpl-3.0</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>ข้อ 15 และ 16 กล่าวถึงการรับประกันและความรับผิด สำเนาหนึ่งฉบับจะติดตั้งมาพร้อมกับ Wild OS</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>บันทึกสำเนา</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>ปิด</translation>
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
            <translation>พื้นที่ที่เก็บไว้ให้ %1</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>กำลังรวบรวมข้อมูลระบบ…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>ไม่มีพาร์ติชันใหม่ใดที่เข้ารหัสได้ ย้อนกลับไปปิดการเข้ารหัส หรือสร้างพาร์ติชันระบบ Wild OS ใหม่</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>ไม่มีดิสก์ที่ติดตั้ง Wild OS ได้</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>ไม่มีรหัสผ่านดิสก์สำหรับล็อกดิสก์</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
เอาต์พุต:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
ไม่มีเอาต์พุตจากคำสั่ง</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>พารามิเตอร์ไม่ถูกต้องสำหรับการเรียกการทำงาน</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>คำสั่ง &lt;i&gt;%1&lt;/i&gt; หยุดทำงานกะทันหัน</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>คำสั่ง &lt;i&gt;%1&lt;/i&gt; ทำงานไม่เสร็จภายใน %2 วินาที</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>เริ่มคำสั่ง &lt;i&gt;%1&lt;/i&gt; ไม่ได้</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>คำสั่ง &lt;i&gt;%1&lt;/i&gt; จบการทำงานด้วยรหัสออก %2</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>คำสั่งภายนอกหยุดทำงานกะทันหัน</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>คำสั่งภายนอกทำงานไม่เสร็จ</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>เริ่มคำสั่งภายนอกไม่ได้</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>คำสั่งภายนอกจบการทำงานโดยมีข้อผิดพลาด</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>เกิดข้อผิดพลาดภายในขณะเริ่มคำสั่ง</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>ดิสก์นี้</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>ตัวติดตั้งไม่สามารถเปลี่ยนขนาดพาร์ติชัน %1 บนดิสก์ '%2'</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>ตัวติดตั้งไม่สามารถตั้งค่าแฟล็กบนพาร์ติชัน %1</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>แสดงวิธีทำ</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>ยังไม่มีอะไรบนพีซีเครื่องนี้เปลี่ยนแปลง</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>ยังไม่มีอะไรเปลี่ยนแปลง</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>กำลังตรวจสอบ</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>ตรวจสอบอีกครั้ง</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>ย้อนกลับ</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>ติดตั้ง</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>ดำเนินการต่อ</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>เริ่มระบบใหม่เดี๋ยวนี้</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>ปิดตัวติดตั้ง</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>คุณยังแทนที่ Windows ได้โดยไม่ต้องเปลี่ยนสิ่งเหล่านี้</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>ยอมรับข้อกำหนดของ Microsoft เพื่อตั้งค่า Windows ทันทีหลังติดตั้ง</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>ภายหลังดูได้ในการตั้งค่า ที่แอป Windows</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>ภายหลังดูได้ในการตั้งค่า ที่เกม</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>ภายหลังดูแอปเหล่านี้ได้ใน Store</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>จะไม่มีอะไรบนดิสก์เปลี่ยนแปลงจนกว่าจะถึงขั้นตอนสุดท้าย</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>คุณจะสร้างบัญชีหลังจากเริ่มระบบใหม่</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>ปล่อยให้ทำงานไปก่อนแล้วค่อยกลับมาได้</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>บันทึกคีย์หรือจดไว้เพื่อดำเนินการต่อ</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>เริ่มใหม่</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>สร้างแท่ง USB ใหม่เพื่อดำเนินการต่อ</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>ตำแหน่งที่จะติดตั้ง</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>ติดตั้ง</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>ติดตั้ง Wild OS</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>ช่วยเลือก</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>รับความช่วยเหลือ</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>ข้อมูลการดีบัก</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>ปิดตัวติดตั้ง</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>การตั้งค่าของคุณ</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>โปรแกรม Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>เกม</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>แอป</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>คำถาม</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>ภาษาและแป้นพิมพ์</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>ข้อกำหนด</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>พีซีเครื่องนี้</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>รหัสผ่านดิสก์</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows กำลังใช้ BitLocker</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>การเริ่มต้นระบบอย่างรวดเร็วของ Windows เปิดอยู่</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot เปิดอยู่</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>กำลังใช้แบตเตอรี่</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>เสียบปลั๊กคอมพิวเตอร์ก่อนติดตั้ง หากแบตเตอรี่หมดกลางคัน Wild OS จะเริ่มต้นไม่ได้</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>เสียบปลั๊กอยู่</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows ปิดเครื่องไม่สมบูรณ์</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>พื้นที่เพียงพอ</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>มีพื้นที่ว่าง %1 GB บน Windows (C:) Wild OS ต้องใช้ 40 GB</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Secure Boot ปิดอยู่</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS ทำงานได้ทั้งสองแบบ คุณไม่ต้องเปลี่ยน</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS ติดตั้งแบบนี้ได้เช่นกัน ไม่ต้องเปลี่ยนอะไร</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) เกือบเต็มแล้ว</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows มีพื้นที่ว่าง %1 GB และ Wild OS ต้องใช้ 40 GB จากพื้นที่นั้นเพื่ออยู่ควบคู่กับ Windows</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>ดิสก์ %1 GB ของคุณมีพื้นที่พอ Wild OS ต้องใช้ 40 GB</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>พื้นที่ไม่พอ</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS ต้องใช้ดิสก์ขนาดอย่างน้อย 40 GB ดิสก์ที่ใหญ่ที่สุดในเครื่องนี้มี %1 GB</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>การเข้ารหัสไดรฟ์ของ Windows เอง ระงับไว้ใน Windows เพื่อให้ลดขนาดไดรฟ์ของ Windows ได้</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>ทำให้ Windows อยู่ในสภาพกึ่งหลับ ซึ่งอาจทำให้ไฟล์ที่เปิดจากระบบอื่นเสียหายได้</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS ใช้งานร่วมกับสิ่งนี้ได้ จึงเปิดไว้ได้เลย</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>เสียบปลั๊กไว้จนกว่าจะติดตั้งเสร็จ</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>ไดรฟ์ของ Windows ยังถูกทำเครื่องหมายว่าใช้งานอยู่ จึงยังลดขนาดไม่ได้ ปิดเครื่องจาก Windows ให้สมบูรณ์ก่อน</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>พีซีเครื่องนี้เริ่มทำงานในโหมด BIOS แบบเดิม</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>แท่ง USB นี้เสียหาย</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>อ่านไฟล์บางไฟล์ในแท่งนี้ไม่ได้ การติดตั้งจึงจะล้มเหลว ดาวน์โหลด Wild OS อีกครั้งแล้วสร้างแท่งใหม่</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>ปกป้องไฟล์ของคุณ</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>รหัสผ่านดิสก์</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>สั้นเกินไป</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>อ่อน</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>พอใช้</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>ดี</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>รัดกุม</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>พิมพ์อีกครั้ง</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>รหัสผ่านตรงกัน</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>รหัสผ่านยังไม่ตรงกัน</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>สร้างคีย์การกู้คืน</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS ล็อกส่วนของตนบนดิสก์ด้วยรหัสผ่านที่คุณพิมพ์ทุกครั้งที่พีซีเริ่มทำงาน</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>เข้ารหัสดิสก์นี้</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>แนะนำ หากไม่มีรหัสผ่าน จะไม่มีใครอ่านสิ่งที่อยู่ในดิสก์ได้</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>ใครก็ตามที่มีพีซีเครื่องนี้ หรือถอดดิสก์ออกไป จะอ่านไฟล์ของคุณได้</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>ใช้อย่างน้อย 8 ตัวอักษร</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>วิธีสำรองในการเข้าใช้หากลืมรหัสผ่าน คุณจะบันทึกหรือจดไว้ในตอนท้าย</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>หากทำทั้งรหัสผ่านและคีย์การกู้คืนหาย จะไม่มีใครกู้ไฟล์ของคุณกลับมาได้ แม้แต่เรา</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>หากทำรหัสผ่านหาย จะไม่มีใครกู้ไฟล์ของคุณกลับมาได้ แม้แต่เรา</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>เปิดการเข้ารหัสภายหลังไม่ได้ นอกจากจะติดตั้งใหม่</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>ติดตั้ง Wild OS แล้ว</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>คีย์การกู้คืนของคุณ</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>บันทึกลงแฟลชไดรฟ์ USB</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>ฉันจดไว้แล้ว</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>ค้นหาอีกครั้ง</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>เพิ่มคีย์การกู้คืนไม่ได้ จึงมีเพียงรหัสผ่านดิสก์ของคุณเท่านั้นที่ปลดล็อกดิสก์ได้</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>การติดตั้งไม่เสร็จสมบูรณ์</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>อีกหนึ่งอย่างก่อนเริ่มระบบใหม่ เก็บคีย์นี้ไว้ที่อื่นที่ไม่ใช่พีซีเครื่องนี้</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>เริ่มระบบใหม่ตอนนี้ จากนั้นคุณจะสร้างบัญชีและเชื่อมต่อ Wi-Fi</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>ถอดแฟลชไดรฟ์ USB ออก แล้วเริ่มระบบใหม่ จากนั้นคุณจะสร้างบัญชี เชื่อมต่อ Wi-Fi และนำไฟล์ของคุณมา</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>ถอดแฟลชไดรฟ์ USB ออก แล้วเริ่มระบบใหม่ จากนั้นคุณจะสร้างบัญชีและเชื่อมต่อ Wi-Fi</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>ใช้ปลดล็อกดิสก์หากคุณลืมรหัสผ่าน คีย์นี้จะแสดงเพียงครั้งนี้ครั้งเดียว</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, เสียบอยู่</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>บันทึกที่นี่</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>ไม่พบแฟลชไดรฟ์ USB</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>เสียบแฟลชไดรฟ์อื่นที่ไม่ใช่อันที่มี Wild OS แล้วกด “ค้นหาอีกครั้ง”</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>คุณจดคีย์การกู้คืนไว้แล้ว</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>บันทึกคีย์การกู้คืนลงแฟลชไดรฟ์ USB แล้ว</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>เมื่อพีซีเริ่มทำงาน จะมีเมนูให้เลือก Wild OS หรือ Windows</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>เมื่อพีซีเริ่มทำงาน จะมีเมนูให้เลือก Wild OS หรืออีกระบบหนึ่ง</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>การติดตั้งหยุดขณะเตรียมดิสก์ ไม่มีการเพิ่มอะไรลงในเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>การติดตั้งหยุดขณะล็อกดิสก์ด้วยรหัสผ่านของคุณ ไม่มีการเพิ่มอะไรลงในเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>การติดตั้งหยุดขณะคัดลอกไฟล์ระบบ ไม่มีการเพิ่มอะไรลงในเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>การติดตั้งหยุดขณะนำตัวเลือกของคุณไปใช้ ไม่มีการเพิ่มอะไรลงในเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>การติดตั้งหยุดขณะตั้งค่าเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>เกิดอะไรขึ้น</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>สิ่งที่ควรลอง</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>ใช้พอร์ต USB อื่น หรือสร้างแฟลชไดรฟ์ใหม่บนคอมพิวเตอร์เครื่องอื่น แล้วเริ่มใหม่ตั้งแต่ต้น</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>เริ่มใหม่ตั้งแต่ต้น หากหยุดที่เดิม ให้ขอความช่วยเหลือที่ wildos.io และส่งบันทึกไปด้วย</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>รายละเอียดทั้งหมด</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>บันทึกเป็น installation.log ในโฟลเดอร์หลักของเซสชันนี้แล้ว</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>บันทึกนี้บอกสิ่งที่ตัวติดตั้งทำทีละขั้นตอน</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>เปิดบันทึก</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>ยังไม่ได้ยอมรับสัญญาอนุญาต</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS จะติดตั้งหลังจากทำเครื่องหมายในช่องที่หน้าแรกแล้วเท่านั้น ไม่มีอะไรบนคอมพิวเตอร์เครื่องนี้ถูกเปลี่ยนแปลง</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>เพิ่มคีย์การกู้คืนไม่ได้</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>รหัสผ่านดิสก์หรือคีย์การกู้คืนหายไปจากตัวติดตั้งก่อนที่จะเพิ่มคีย์ได้</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>ตัวติดตั้งไม่พบพาร์ติชันที่เข้ารหัสสำหรับเพิ่มคีย์</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup เพิ่มคีย์ลงใน {} ไม่ได้: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>ติดตั้ง Wild OS</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>ตัวติดตั้งระบบ</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>ติดตั้ง Wild OS ลงในคอมพิวเตอร์เครื่องนี้</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>ติดตั้ง;ตัวติดตั้ง;calamares;ตั้งค่า;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>ค้นหาเค้าโครง</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>ไม่มีเค้าโครงที่ตรงกับ “%1”</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>เลือกภาษาและแป้นพิมพ์ของคุณ</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS จะใช้ค่าเหล่านี้ตั้งแต่ตอนนี้ และหลังติดตั้งแล้วด้วย</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>ภาษา</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>ค้นหาภาษา</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>ไม่มีภาษาที่ตรงกับ “%1”</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>คีย์บอร์ด</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>ลองแป้นของคุณ</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>พิมพ์ตัวอักษรและสัญลักษณ์สักสองสามตัว เช่น %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>รหัสผ่านดิสก์จะพิมพ์ด้วยแป้นพิมพ์นี้ ตรวจสอบสัญลักษณ์ที่คุณใช้ในรหัสผ่านด้วย</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>ซอฟต์แวร์เสรี ไม่มีการรับประกัน</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>คุณใช้ คัดลอก แก้ไข และแบ่งปันได้</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>ให้มาตามสภาพ ไม่มีการรับประกัน</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>ไม่มีใครรับรองว่า Wild OS จะทำงานบนพีซีเครื่องนี้ เหมาะกับงานใดงานหนึ่ง หรือไม่มีข้อบกพร่อง</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>ผู้จัดทำไม่ต้องรับผิด</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>สำรองข้อมูลก่อนดำเนินการต่อ</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>การติดตั้งจะเปลี่ยนแปลงดิสก์ของคุณ คัดลอกสิ่งที่คุณเสียไปไม่ได้ไปยังที่ปลอดภัยก่อน</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>อ่านสัญญาอนุญาตฉบับเต็ม</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS ใช้งานฟรีและเป็นโอเพนซอร์ส นี่คือความหมายของสิ่งนั้นก่อนที่คุณจะติดตั้ง</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>เผยแพร่ภายใต้ GNU General Public License เวอร์ชัน 3 หรือใหม่กว่า ไม่มีค่าใช้จ่ายและไม่ต้องมีบัญชี</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>หากไฟล์หรืองานสูญหาย หรือพีซีไม่เริ่มทำงาน โครงการและผู้มีส่วนร่วมจะไม่รับผิดชอบ เท่าที่กฎหมายอนุญาต</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>ฉันยอมรับว่า Wild OS ไม่มีการรับประกัน และฉันติดตั้งโดยรับความเสี่ยงเอง</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>ซอฟต์แวร์อื่นมีข้อกำหนดของตัวเอง ได้แก่ Brave ไดรเวอร์ฮาร์ดแวร์ และทุกอย่างที่คุณเพิ่มจาก Store ส่วนโปรแกรม Windows ต้องใช้สิทธิ์การใช้งาน Windows ของคุณเองและข้อกำหนดของ Microsoft</translation>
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
            <translation>จดหมายและปฏิทิน</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>บันทึก</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>การตั้งค่าของคุณ</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>โปรแกรม Windows</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>เกม</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>แอป</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Windows ตัวจริงทำงานอยู่เบื้องหลังโดยที่คุณไม่เห็น โปรแกรมต่างๆ จะแสดงในเมนูเริ่มเหมือนแอปอื่นๆ</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>เลือกว่าคุณได้เกมมาจากที่ใด Wild OS จะติดตั้งแอปเหล่านั้นและเปิดสิ่งที่จำเป็นให้</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>คุณต้องการใช้โปรแกรม Windows หรือไม่</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>พีซีเครื่องนี้มีหน่วยความจำ %1 GB แต่ฟีเจอร์นี้ต้องใช้ 8 GB จึงเปิดใช้ที่นี่ไม่ได้</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>คุณต้องการเล่นเกมหรือไม่</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>ตั้งค่าพีซีเครื่องนี้ให้พร้อมใช้ Steam เกม Windows ส่วนใหญ่เล่นที่นี่ได้โดยไม่ต้องมี Windows</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>ให้ฉันเลือกเอง</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>คุณต้องการใช้เบราว์เซอร์ใด</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>ต้องการให้ Wild OS ทำงานแบบใด</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>ประสบการณ์เต็มรูปแบบ</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>เอฟเฟกต์กระจก ภาพเคลื่อนไหว และวิดเจ็ต ปรับแต่งให้ทำงานเร็ว เหมาะที่สุดกับหน่วยความจำ 8 GB ขึ้นไป</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>ประหยัดหน่วยความจำ</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>ทำงานเบื้องหลังน้อยลง และบีบอัดหน่วยความจำเมื่อไม่ได้ใช้ เหมาะที่สุดกับพีซีรุ่นเก่า</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>พีซีเครื่องนี้ทำได้หรือไม่</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>หน่วยความจำ</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>พีซีเครื่องนี้มี %1 GB ต้องใช้ 8 GB</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>เวอร์ชวลไลเซชัน</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>เปิดอยู่</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>ปิดอยู่ในเฟิร์มแวร์ของพีซีเครื่องนี้ ต้องเปิดก่อน ใช้เวลาเพียงหนึ่งนาที</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>สิทธิ์การใช้งาน Windows</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>พีซีเครื่องนี้มาพร้อมกับ Windows 11 Pro จึงใช้สิทธิ์การใช้งานของเครื่องเอง ไม่ต้องซื้ออะไร</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>พีซีเครื่องนี้มาพร้อมกับ Windows Home ระบบจะขอคีย์ Windows 11 Pro ระหว่างการตั้งค่า</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>พีซีเครื่องนี้มาพร้อมกับสิทธิ์การใช้งาน Windows จึงใช้สิทธิ์นั้น หากเป็นของ Windows Home ระบบจะขอคีย์ Windows 11 Pro ระหว่างการตั้งค่า</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>ตัวเลือกของคุณ</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>หน่วยความจำที่ Windows ใช้ได้</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>เฉพาะเมื่อเปิดโปรแกรม Windows อยู่</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>จะตั้งค่าเมื่อใด</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>ประมาณ 35 นาทีในเบื้องหลัง คุณใช้พีซีได้ในระหว่างนั้น</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>ทันทีหลังติดตั้ง</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>ฉันจะเริ่มเองภายหลัง</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>ฉันยอมรับข้อกำหนดสิทธิ์การใช้งานของ Microsoft สำหรับ %1</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>ร้านค้าที่ใหญ่ที่สุด เกม Windows ส่วนใหญ่ในนั้นเล่นที่นี่ได้ทันที</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games และ GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>ทั้งสองอย่างในที่เดียว ผ่านแอป Heroic</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>เริ่มด้วยวิธีใหม่</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>เริ่มด้วยวิธีเก่า</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>ตัวติดตั้งนี้เริ่มในโหมด UEFI</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Secure Boot</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>ปิดอยู่ Wild OS จะแนะนำวิธีเปิดทีละขั้นตอนหลังติดตั้ง</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>ชิปความปลอดภัย</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>พีซีเครื่องนี้มีชิป TPM 2.0</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>เกมเหล่านี้ต้องใช้ชิป TPM 2.0 แต่พีซีเครื่องนี้ไม่มี</translation>
        </message>
        <message>
            <source>No</source>
            <translation>ไม่</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>ใช่</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>เอกสาร</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>สเปรดชีต</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>งานนำเสนอ</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>อีเมล กิจกรรม บุคคล และงาน</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>บันทึกย่อและรายการ</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>มีห้าคำถาม เปลี่ยนคำตอบใดก็ได้ภายหลังในการตั้งค่า</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>ปิดสิ่งที่คุณไม่ต้องการ ทุกอย่างยังคงอยู่ใน Store</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>เช่น Microsoft Office โดยใช้ Windows ตัวจริงที่ทำงานเบื้องหลัง ใช้พื้นที่ดิสก์ 45 GB และต้องมีสิทธิ์การใช้งาน Windows 11 Pro</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>คุณต้องการแอปสำนักงานของ Wild OS ไหม</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, จดหมายและปฏิทิน และบันทึก ส่วนเพลง วิดีโอ PDF และ Capture มีให้ไม่ว่าจะเลือกแบบใด</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>ทั้งหมด</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>ไม่มี</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave มีมาให้ในตัว และบล็อกโฆษณากับตัวติดตาม</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 จะติดตั้งเมื่อคุณลงชื่อเข้าใช้ครั้งแรก และจะเป็นเบราว์เซอร์เริ่มต้น</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>ไม่พบในพีซีเครื่องนี้ ระบบจะขอคีย์ Windows 11 Pro ระหว่างการตั้งค่า</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>อ่านข้อกำหนดของ Microsoft</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>เกมออนไลน์ที่มีระบบป้องกันการโกง</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>บางเกมเริ่มได้เฉพาะบนพีซีที่พิสูจน์ได้ว่าไม่ถูกดัดแปลง ตัวเลือกนี้เตรียมพีซีให้พร้อมสำหรับเกมเหล่านั้น</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>พีซีเครื่องนี้ใช้ระบบป้องกันการโกงได้ไหม</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>ระบบป้องกันการโกงไม่มีทางทำงานในโหมดแบบเดิมได้ เริ่มตัวติดตั้งใหม่ในโหมด UEFI ก่อน</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>การรองรับ 32 บิต ซึ่ง Steam และเกมจำนวนมากต้องใช้ จะเปิดให้คุณโดยอัตโนมัติ</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>เตรียมดิสก์</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>กำลังเตรียมดิสก์</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>การเข้ารหัส</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>กำลังล็อกดิสก์ด้วยรหัสผ่านของคุณ</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>ไฟล์ระบบ</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>กำลังคัดลอกไฟล์ระบบ</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>การตั้งค่า</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>เมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>กำลังตั้งค่าเมนูเริ่มต้นระบบ</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>ยังทำขั้นตอนนี้อยู่ คอมพิวเตอร์บางเครื่องใช้เวลาหลายนาทีที่ขั้นตอนนี้</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>ยังทำขั้นตอนนี้อยู่ ผ่านไปแล้ว %n นาที คอมพิวเตอร์บางเครื่องใช้เวลาหลายนาทีที่ขั้นตอนนี้</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>กำลังติดตั้ง Wild OS</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>ใช้เวลาประมาณ 10 นาที คุณปล่อยให้ทำงานแล้วค่อยกลับมาได้</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>เก็บขั้นสุดท้าย</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>กำลังคำนวณเวลาที่เหลือ</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>เหลือเวลาประมาณหนึ่งนาที</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>เหลือเวลาประมาณ %n นาที</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>ความคืบหน้าการติดตั้ง</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>ปิด</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>เสร็จสิ้น</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>ตอนนี้</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>สุดท้าย</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>ถัดไป</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>กำลังนำภาษา แป้นพิมพ์ และตัวเลือกของคุณไปใช้</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>ทุกอย่างเริ่มที่นี่</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>กดแป้น Windows แล้วพิมพ์ “เริ่ม” จะค้นหาแอป ไฟล์ และการตั้งค่าในพีซีเครื่องนี้ และสิ่งที่คุณพิมพ์จะไม่ออกไปจากเครื่อง</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>จดหมายและปฏิทินในตัว</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>เพิ่มบัญชีอีเมลครั้งเดียว ข้อความ กิจกรรม และบุคคลของคุณจะอยู่รวมกัน</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>เปิดไฟล์ที่คุณมีอยู่</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write และ Slides เปิดและบันทึกไฟล์ Excel, Word และ PowerPoint ได้</translation>
        </message>
    </context>
    <context>
        <name>summaryq</name>
        <message>
            <source>%1, %2</source>
            <extracomment>The name of a disk and its size.</extracomment>
            <translation>%1 (%2)</translation>
        </message>
        <message>
            <source>Ready to install</source>
            <translation>พร้อมติดตั้ง</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, ไม่ได้เข้ารหัส</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>ตำแหน่ง</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>ระบบอื่น</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>จะลบ</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>ไม่มี</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>ทุกอย่างบนดิสก์นี้</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>เปลี่ยน</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>ระบบป้องกันการโกง</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>โปรแกรม Windows</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 และแอปสำนักงาน %2 จาก 5 แอป</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>มาพร้อมกับ</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>หลังลงชื่อเข้าใช้</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, ตั้งค่าในเบื้องหลัง</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>ไม่มีอะไรต้องตั้งค่าเพิ่ม</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>นี่คือขั้นตอนสุดท้ายก่อนที่จะมีอะไรบนดิสก์เปลี่ยนแปลง</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1 ไม่รวมแอปสำนักงาน</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 และแอปสำนักงานทั้งหมด</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, ประหยัดหน่วยความจำ</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, ประสบการณ์เต็มรูปแบบ</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>อยู่ข้าง Windows ซึ่งจะลดขนาดเหลือ %1</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>อยู่ข้างอีกระบบหนึ่ง ซึ่งจะลดขนาดเหลือ %1</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>แทนที่ %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>แทนที่ Windows</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>ทั้งดิสก์</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>พาร์ติชันที่คุณตั้งค่าไว้</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, เข้ารหัส</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>รวมถึง Windows พร้อมไฟล์และโปรแกรมทั้งหมด</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>รวมถึงอีกระบบหนึ่งพร้อมไฟล์ทั้งหมด</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>ภาษา</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, แป้นพิมพ์ %2</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>ใช้เวลาประมาณ 10 นาที เสียบปลั๊กพีซีไว้ตลอด</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>กำลังตรวจสอบคอมพิวเตอร์เครื่องนี้</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>ติดตั้ง Wild OS บนคอมพิวเตอร์เครื่องนี้ไม่ได้</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>พีซีเครื่องนี้</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>ต้องเปลี่ยนหนึ่งอย่างใน Windows ก่อนที่ Wild OS จะอยู่ข้าง Windows ได้ หากแทนที่ Windows ไม่ต้องเปลี่ยนอะไร</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>ต้องเปลี่ยนสองอย่างใน Windows ก่อนที่ Wild OS จะอยู่ข้าง Windows ได้ หากแทนที่ Windows ไม่ต้องเปลี่ยนทั้งสองอย่าง</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>ต้องเปลี่ยนสามอย่างใน Windows ก่อนที่ Wild OS จะอยู่ข้าง Windows ได้ หากแทนที่ Windows ไม่ต้องเปลี่ยนเลย</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>มีหนึ่งอย่างที่คุณต้องดู</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>ทุกอย่างพร้อมสำหรับ Wild OS แล้ว</translation>
        </message>
    </context>
</TS>
