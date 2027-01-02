<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="tr">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>Kurulum programı kapatılsın mı?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>Burada yaptığınız seçimlerin hiçbiri saklanmaz ve diskiniz olduğu gibi kalır.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>Hata</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>Kurulum Başarısız Oldu</translation>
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
            <translation>%1 bu diskte zaten yüklü. Yeniden yüklemek, onun ve diskteki diğer her şeyin yerini alır.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>Önyükleyicinin yükleneceği yer:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>Başlangıç bölümü:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>Takas alanı yok</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 yerine %2 yükle</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Bir bölümün yerine yükle</translation>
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
            <translation>Takas dosyası</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>Bu depolama aygıtında halihazırda bir işletim sistemi var; ancak &lt;strong&gt;%1&lt;/strong&gt; bölümleme tablosu, gereken &lt;strong&gt;%2&lt;/strong&gt; tablosundan farklı.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Bu diskin bir kısmı canlı oturum tarafından kullanılıyor, bu nedenle Wild OS onu değiştiremez. Başka bir disk seçin.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Bu disk, çalışmayan bir RAID kümesine ait, bu nedenle Wild OS onu değiştiremez. Başka bir disk seçin.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>Bu bilgisayarda %1 bulundu, ancak %2 onun yanında yer açamıyor. Boş alan yetersiz olabilir veya BitLocker ile kilitlenmiş olabilir.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>Bu bilgisayarda başka sistemler bulundu, ancak %1 onların yanında yer açamıyor.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>%1 nereye yüklensin?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>başka bir sistem</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 ve Windows programları için %2 gerekir. %1 için daha fazla yer ayırın veya “Kurulumunuz” adımında Windows programlarını kapatın.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 ve içindeki tüm dosyalar silinir.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 ve içindeki %2 dosya silinir.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1, kendisi ve Windows programları için %2, dosyalarınız için %3 alır.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1, kendisi için %2, dosyalarınız için %3 alır.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>Diskin tamamını %1 alır. %2 ve içindeki tüm dosyalar silinir.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>Diskin tamamını %1 alır. Diğer sistemler ve içlerindeki tüm dosyalar silinir.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1 için %2 kalır, şu anda %3 kullanılıyor.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1 için %2 gerekir. Daha fazla yer ayırın.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>Bölümleri ve her birinin ne için olduğunu seçin. Deneyimli kullanıcılar içindir.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>Saklamak istediğiniz her şeyi önce kopyalayın.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>Zaten yüklü olan %1 ve dosyalarınız dahil diskteki her şey silinir.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>Diskteki her şey silinir.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>%1 ile içindeki tüm dosyalar ve programlar dahil bu diskteki her şey silinir. Saklamak istediğiniz her şeyi önce kopyalayın.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>%1 ile içindeki %2 dosya ve program dahil bu diskteki her şey silinir. Saklamak istediğiniz her şeyi önce kopyalayın.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>Bu diskteki her şey silinir.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>Bu diskteki her şey silinir. Saklamak istediğiniz her şeyi önce kopyalayın.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>Yarı yarıya</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>%1 için ne kadar yer ayrılsın?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>Şu anda kullanımda. Dosyalar'da çıkarın, sonra yükleyiciyi yeniden başlatın.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>Daha büyük bir birimin parçası.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1 sistemini koru ve %2'u ekle</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>Diğer sistemleri koru ve %1'u ekle</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Windows'ta 40 GB boş alan olana kadar kullanılamaz. “Bu bilgisayar” adımına bakın.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>“Bu bilgisayar” adımındaki Windows ayarları değiştirilene kadar kullanılamaz.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>Bu diskte başka hiçbir şey silinmez.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>Hiçbir şey silinmez.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>Önerilen, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskleri kendiniz ayarlayın</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>En küçük, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>Bu diskteki sistemler buradan başlar.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>Bunların yerine yüklenemez</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Bu bilgisayarda %1 boyutunda bir disk ve içinde %2 var.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>Bu bilgisayarda %1 boyutunda, içinde başka sistem olmayan bir disk var.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>Bu bilgisayarda %1 boyutunda, içinde başka sistemler olan bir disk var.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>Bu, %1 boyutunda bir disk ve içinde %2 var.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>Bu, %1 boyutunda bir disk ve içinde başka sistem yok.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>Bu, %1 boyutunda bir disk ve içinde başka sistemler var.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>Bu eski tür diskte (MBR) %1 için gereken ek bölümlere yer yok.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>Çok küçük. %1 için %2 gerekir.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>Diskin tamamını kullan</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>%1 hangi bölümün yerine geçsin?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>Bölümü siz seçersiniz. O bölüm silinir, yerine %1 gelir ve diğerleri kalır.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>Bilgisayar her başladığında hangisini kullanacağınızı seçersiniz. Hiçbir şey silinmez.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>Bu bilgisayar, %1 kurulumu için en düşük gereksinimleri karşılamıyor.&lt;br/&gt;Kurulum sürdürülemiyor.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>Kurulum programı, “%1” diskinde bölüm oluşturamadı.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>Kurulum programı, %1 üzerinde yeni bir bölüm tablosu oluşturamadı.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>Kurulum programı, %1 bölümünü silemedi.</translation>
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
            <translation>%1, şifreli</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;Başlangıç bölümü için yer yok.&lt;/b&gt; Bu diskte zaten dört ana bölüm var. Birini silin veya genişletilmiş bölümün içindeki bir bölümü kullanın.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;Silinecek: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>Bölüm ekle</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS başlangıç alanı</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>Ne için olduğunu seçin</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>Sil</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>Kullanılmasın</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI başlangıç dosyaları</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI sistemi</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Şifrele</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>Sil ve biçimlendir</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>Bu BIOS bilgisayarında Wild OS sistem bölümüyle birlikte oluşturulur. Başlangıç programı kendisinin bir parçasını burada tutar.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Wild OS sistem bölümüyle birlikte oluşturulur. Disk parolası yazılmadan önce bilgisayara gerekenleri barındırır, bu nedenle hiçbir zaman şifrelenmez.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>Yeni bölüm için gerekli</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>Yeni bölüm</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>Diğer bölüm (%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskleri kendiniz ayarlayın</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Windows ile paylaşılıyor</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>Boyut</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>Takas alanı</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>Tüm değişiklikleri geri al</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>Sistemle aynı parolayı kullanır</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS başlangıç dosyaları</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS sistemi</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>%n yeni bölüm oluşturulacak.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows (C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows ve Wild OS buradan başlar. Wild OS kendi başlangıç girdisini ekler, başka hiçbir şeyi değiştirmez.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows ve dosyaları olduğu gibi kalır.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows verileri</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows kurtarma</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows'a ayrılmış</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows başlangıç dosyaları</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>Üzerindekileri siler ve sıfırdan başlar</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>Dosyalarınız (Home)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>BIOS bilgisayarlarda GPT'den başlatmak için</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>%1 konumuna bağlı</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>Wild OS'un tanıdığı bir dosya sistemi yok</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>henüz biçimlendirilmedi</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>bellek dolduğunda kullanılır</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>bellek dolduğunda kullanılır, şifreli</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 kullanılıyor</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>Diskin her parçasının ne için olduğunu seçin.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>Yeni bölümün ne için olduğunu seçin.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>Boş alan</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>Olduğu gibi kalsın</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>Yeni</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Wild OS sistemi için diskin bir parçasını seçin.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>GB olarak boyut</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>%1 şunun için kullanılsın</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS, sistemi için %1 ister. Bu da çalışır ama dolabilir.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>Hiçbir şey silinmeyecek ve %n yeni bölüm oluşturulacak.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>Hiçbir şey silinmeyecek.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows ve dosyaları. Yanında yer açmak için geri dönüp “Windows sistemini koru ve Wild OS'u ekle” seçeneğini seçin veya Windows'u silmek için bölümü burada silin.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>Kurulum programı, “%2” diskindeki %1 bölümünü biçimlendiremedi.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>Kurulum programı, yönetici haklarıyla çalışmıyor.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>Sistemde yeterli çalışma belleği yok. En az %1 GiB gereklidir.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>Yeterli disk sürücüsü alanı yok. En az %1 GiB disk alanı gereklidir.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>Kurulum yardımı</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>Kurulum yaklaşık 10 dakika sürer. Son adımda “Yükle” düğmesine basana kadar diskinizde hiçbir şey değişmez, bu nedenle önce etrafa göz atabilirsiniz.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Dil ve klavye</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>Tuşlarınızın üzerinde yazan düzeni seçin ve kutuda deneyin. Bu, başka hiçbir şey yüklenmeden önce yazdığınız disk parolası için önemlidir.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Bu bilgisayar</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Bu bilgisayarı denetler. Sarı işaret, Wild OS'un Windows'un yanında yer alabilmesi için Windows'ta değiştirilmesi gereken bir ayardır. Windows'un yerine yüklemek için bunların hiçbiri gerekmez.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Kurulumunuz</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>Bu bilgisayarı nasıl kullanacağınızla ilgili birkaç soru. Atladığınız her şeyi sonra Ayarlar'da ayarlayabilirsiniz.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>Yükleme yeri</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Windows'u koruyup diski paylaştırın, Windows'un yerine yükleyin veya bölümleri kendiniz ayarlayın.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disk parolası</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>Bilgisayar kapalıyken her şeyi kilitler. Kurtarma anahtarı, parolayı unutursanız kullanacağınız yedek bir giriş yoludur.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>Kurulumdan sonra</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>Bilgisayar yeniden başlayınca Wild OS bölgenizi, Wi-Fi ağınızı ve hesabınızı sorar, dosyalarınızı Windows'tan getirebilir.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>Benim için hangisi doğru?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Windows'u koru ve Wild OS'u ekle</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>Windows'a ara sıra hâlâ ihtiyacınız varsa en iyisi budur. İkisi de diskte kalır ve bilgisayarı her açtığınızda hangisinin başlayacağını seçersiniz. Windows dosyalarını korur ve Wild OS'a verdiğiniz alan Windows'un boş alanından alınır.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Windows'un yerine Wild OS'u yükle</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>Windows ile işiniz bittiyse en iyisi budur. Diskteki her şey silinir, bu nedenle önce dosyalarınızı bir USB sürücüye veya çevrimiçi depolamaya kopyalayın. Diskin tamamı Wild OS'a ayrılır.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>Bir bölümün yerine yükle</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Wild OS için zaten bir bölüm oluşturduysanız veya onu başka bir sistemin yerine istiyorsanız en iyisi budur. Bir bölüm seçersiniz ve yalnızca o silinir. Wild OS'un ihtiyaç duyduğu her şey onun içine girer.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>Diskleri kendiniz ayarlayın</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>Bölümleri bilenler için: diskin her parçasının ne için olduğuna, boyutuna ve şifrelenip şifrelenmeyeceğine siz karar verirsiniz.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>Sanallaştırmayı açma</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows programları, işlemcinin sanallaştırma özelliğini gerektiren bir Windows kopyasında çalışır. Bu, bilgisayarın üretici yazılımındaki, yani hiçbir şey başlamadan önce gösterdiği menüdeki bir ayardır. Açmak başka hiçbir şeyi değiştirmez.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>Adı nedir</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V veya SVM Mode. Genellikle Advanced, CPU Configuration veya Security altındadır.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>Bilgisayarı yeniden başlatın. Açılırken Setup veya BIOS için gösterdiği tuşa basın: genellikle F2, Delete, F10 veya Esc.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>Sanallaştırma ayarını bulun ve Enabled olarak ayarlayın.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>Genellikle F10 ile kaydedip çıkın ve bu kurulum programını yeniden başlatın.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>Kurulum programını UEFI modunda başlatma</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>Bu kurulum programı eski yöntemle, eski BIOS modunda başlatıldı. Wild OS bu şekilde de sorunsuz yüklenir, ancak hile önleme kullanan oyunlar modern yöntemle, yani UEFI ile başlatılmış ve Güvenli Önyükleme (Secure Boot) açık bir bilgisayar gerektirir.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>Bilgisayarı USB bellek takılıyken yeniden başlatın. Açılırken önyükleme menüsü tuşuna basın: genellikle F12, F11, F8 veya Esc.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>USB belleğin UEFI ile başlayan girişini seçin.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>UEFI girişi yoksa üretici yazılımı ayarlarını açın (genellikle F2 veya Delete), CSM veya Legacy support seçeneğini kapatın, kaydedin ve yeniden deneyin.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Windows'ta BitLocker'ı duraklatma</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker, Windows'un kendi sürücü şifrelemesidir. Açıkken Windows dışındaki hiçbir şey Windows sürücüsünü güvenle küçültemez; Wild OS ise yeri bu şekilde açar. Askıya alma, Windows bir sonraki yeniden başlatılana kadar sürer, ardından Windows onu kendiliğinden yeniden açar.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>İlk adımdan önce</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Microsoft hesabınızın parolasını bildiğinizden veya BitLocker kurtarma anahtarınızın elinizde olduğundan emin olun. Windows bunları isteyebilir.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>Bilgisayarı yeniden başlatın ve Windows'u açın.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>Ayarlar'ı, ardından “Gizlilik ve güvenlik”i, ardından “Cihaz şifrelemesi”ni açın. Bazı sürümlerde bunun yerine Başlat menüsünde “BitLocker'ı Yönet” ifadesini arayın.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>“Korumayı askıya al” (veya “Cihaz şifrelemesini kapat”) seçeneğini seçip onaylayın.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Windows'tan doğrudan bu kurulum programına yeniden başlatın, ardından “Yeniden denetle” düğmesine basın.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Windows'ta Hızlı Başlatma'yı kapatma</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>Hızlı Başlatma bir Windows ayarıdır. Bilgisayarı kapattığınızda Windows gerçekten kapanmaz: kendini diske kaydeder ve Windows sürücüsünü kullanımda bırakır. Bu durumda o sürücüyü başka bir sistemden değiştirmek dosyaların kaybolmasına veya bozulmasına yol açabilir. Hızlı Başlatma kapalıyken Windows birkaç saniye daha yavaş başlar ve düzgün kapanır.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Windows'u başlatın; Denetim Masası'nı, ardından “Donanım ve Ses”i, ardından “Güç Seçenekleri”ni açın.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>Solda “Güç düğmelerinin yapacaklarını seçin” öğesini seçin.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>“Şu anda kullanılamayan ayarları değiştir” öğesini seçin.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>“Hızlı başlatmayı aç” kutusunun işaretini kaldırın ve “Değişiklikleri kaydet” düğmesine basın.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Windows'u kapatın, bu kurulum programını yeniden başlatın ve “Yeniden denetle” düğmesine basın.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Windows'u tamamen kapatma</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>Windows geçen sefer kapanmayı tamamlamadı, bu nedenle sürücüsü hâlâ kullanımda olarak işaretli. Düzgün şekilde kapatmak bunu giderir.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Windows'u başlatın ve oturum açın.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Başlat menüsünde “Kapat”ı seçerken Shift tuşunu basılı tutun.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>Bu kurulum programını yeniden başlatın ve “Yeniden denetle” düğmesine basın.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Windows'ta yer açma</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS'a 40 GB gerekir; bu, Windows sürücüsündeki boş alandan alınır. Windows zaten kullandığı alanı korur.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Windows'u başlatın; Ayarlar'ı, ardından “Sistem”i, ardından “Depolama”yı açın.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>“Temizleme önerileri”ni kullanın, Geri Dönüşüm Kutusu'nu boşaltın ve videolar gibi büyük dosyaları başka bir sürücüye taşıyın.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>En az 45 GB boş alan olduğunda bu kurulum programını yeniden başlatın ve “Yeniden denetle” düğmesine basın.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>Disk parolası hakkında</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS, diskin kendisine ait kısmını şifreler. Disk parolası veya kurtarma anahtarı olmadan içindekiler okunamaz; diski çıkaran biri bile okuyamaz.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>Kurtarma anahtarı</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>Diskin kilidini açmanın ikinci yolu. Kurulumun sonunda bir USB belleğe kaydedin veya bir yere yazın ve bu bilgisayardan uzakta saklayın.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>Şifreleme kullanmamak</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>Biraz daha hızlı başlar, ancak bilgisayarınızı eline geçiren herkes dosyalarınızı okuyabilir.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>Kurulum günlüğü</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Kapat</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB sürücü</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>Bu sürücü açılamadı. Başka bir tane deneyin.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS kurtarma anahtarı</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Disk parolası unutulursa bu anahtar, Wild OS yüklediğiniz bilgisayarın diskinin kilidini açar. O bilgisayardan başka bir yerde saklayın.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>Anahtar bu sürücüye yazılamadı. Başka bir tane deneyin.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>Lisansın bir kopyasını kaydet</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>Metin dosyaları (*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>Lisans dosyası okunamadı.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>Lisans oraya kaydedilemedi. Başka bir klasör veya sürücü deneyin.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU Genel Kamu Lisansı</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU Genel Kamu Lisansı, sürüm 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>Sürüm 3, 29 Haziran 2007</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>Değiştirilmemiş tam metin. Yalnızca İngilizce.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>Lisans dosyası bu sistemde eksik. GNU Genel Kamu Lisansı gnu.org/licenses/gpl-3.0 adresinde bulunur.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>15. ve 16. bölümler garanti ve sorumluluğu kapsar. Bir kopyası Wild OS ile birlikte yüklenir.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>Kopyasını kaydet</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>Kapat</translation>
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
            <translation>%1 için korunan alan</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>Sistem bilgisi toplanıyor…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>Yeni bölümlerin hiçbiri şifrelenemez. Geri dönüp şifrelemeyi kapatın veya yeni bir Wild OS sistem bölümü oluşturun.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Wild OS'un yüklenebileceği bir disk yok.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>Diski kilitlemek için bir disk parolası yok.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
Çıktı:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
Komut çıktısı yok.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>Süreç iş çağrısı için hatalı parametreler.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; komutu çöktü.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; komutu, işini %2 saniyede bitiremedi.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; komutu başlatılamadı.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; komutu, %2 çıkış kodu ile işini bitirdi.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>Dış komut çöktü.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>Dış komut işini bitiremedi.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>Dış komut başlatılamadı.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>Dış komut, işini hatalarla bitirdi.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>Komut başlatılırken içsel hata.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>Bu disk</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>Kurulum programı, “%2” diski üzerindeki %1 bölümünü yeniden boyutlandıramadı.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>Kurulum programı, %1 bölümüne bayrakları ayarlayamadı.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>Nasıl yapılacağını göster</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>Bu bilgisayarda henüz hiçbir şey değişmedi.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>Henüz hiçbir şey değişmedi.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>Denetleniyor</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>Yeniden denetle</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>Geri</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Yükle</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>Devam</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>Şimdi yeniden başlat</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Kurulum programını kapat</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>Bunları değiştirmeden de Windows'un yerine Wild OS'u yükleyebilirsiniz.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>Windows'u yüklemeden hemen sonra kurmak için Microsoft'un koşullarını kabul edin.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>Bunu sonra Ayarlar'da, Windows uygulamaları altında bulabilirsiniz.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>Bunu sonra Ayarlar'da, Oyun altında bulabilirsiniz.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>Bunları sonra Store'da bulabilirsiniz.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>Son adıma kadar diskinizde hiçbir şey değişmez.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>Hesabınızı yeniden başlatmadan sonra oluşturursunuz.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>Çalışır durumda bırakıp sonra dönebilirsiniz.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>Devam etmek için anahtarı kaydedin veya bir yere yazın.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>Baştan başla</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>Devam etmek için yeni bir USB bellek hazırlayın.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>Yükleme yeri</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>Yükle</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Wild OS'u yükle</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>Seçim yardımı</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>Yardım al</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>Hata ayıklama bilgileri</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>Kurulum programını kapat</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Kurulumunuz</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows programları</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Oyunlar</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Uygulamalar</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>Sorular</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>Dil ve klavye</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>Koşullar</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Bu bilgisayar</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disk parolası</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows, BitLocker kullanıyor</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows Hızlı Başlatma açık</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Güvenli Önyükleme açık</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Pille çalışıyor</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Yüklemeden önce bilgisayarı prize takın. Pil yarı yolda biterse Wild OS başlamaz.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Prize takılı</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows tam olarak kapanmadı</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Yeterli alan var</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows (C:) üzerinde %1 GB boş. Wild OS'a 40 GB gerekir.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Güvenli Önyükleme kapalı</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS her iki durumda da çalışır. Değiştirmeniz gerekmez.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS bu şekilde de yüklenir. Değiştirilecek bir şey yok.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows (C:) neredeyse dolu</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows'ta %1 GB boş alan var. Wild OS'un Windows'un yanına kurulması için bunun 40 GB'ı gerekir.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1 GB'lık diskinizde yer var. Wild OS'a 40 GB gerekir.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Yeterli alan yok</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS için en az 40 GB'lık bir disk gerekir. Buradaki en büyük disk %1 GB.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows'un kendi sürücü şifrelemesi. Sürücüsünün küçültülebilmesi için Windows'ta askıya alın.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows'u yarı uykuda tutar. Bu, başka bir sistemden açılan dosyalara zarar verebilir.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS bununla çalışır, bu yüzden açık bırakın.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Yükleme bitene kadar prize takılı tutun.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows sürücüsü hâlâ kullanımda olarak işaretli, bu yüzden henüz küçültülemez. Önce Windows'u düzgün şekilde kapatın.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Bu bilgisayar eski BIOS modunda başlıyor</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Bu USB bellek hasarlı</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Üzerindeki bazı dosyalar okunamıyor, bu yüzden kurulum başarısız olurdu. Wild OS'i yeniden indirin ve yeni bir bellek hazırlayın.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>Dosyalarınızı koruyun</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>Disk parolası</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>Çok kısa</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>Zayıf</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>Orta</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>İyi</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>Güçlü</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>Yeniden yazın</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>Parolalar eşleşiyor</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>Parolalar henüz eşleşmiyor</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>Kurtarma anahtarı oluştur</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS, diskin kendine ait bölümünü bilgisayar her başladığında yazdığınız bir parolayla kilitler.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>Bu diski şifrele</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>Önerilir. Parola olmadan içindekileri kimse okuyamaz.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>Bu bilgisayarı ele geçiren veya diskini çıkaran herkes dosyalarınızı okuyabilir.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>En az 8 karakter kullanın.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>Parolayı unutursanız yedek bir giriş yolu. Anahtarı sonunda kaydeder veya bir yere yazarsınız.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>Hem parolayı hem de kurtarma anahtarını kaybederseniz dosyalarınızı kimse geri getiremez, biz bile.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>Parolayı kaybederseniz dosyalarınızı kimse geri getiremez, biz bile.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>Yeniden yüklemeden şifrelemeyi sonradan açamazsınız.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS yüklendi</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>Kurtarma anahtarınız</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>USB belleğe kaydet</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>Bir yere yazdım</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>Yeniden ara</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>Kurtarma anahtarı eklenemedi, bu nedenle diskin kilidini yalnızca disk parolanız açar.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>Kurulum tamamlanmadı</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>Yeniden başlatmadan önce bir şey daha. Bu anahtarı bu bilgisayardan başka bir yerde saklayın.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>Şimdi yeniden başlatın. Ardından hesabınızı oluşturup Wi-Fi'ye bağlanırsınız.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>USB belleği çıkarıp yeniden başlatın. Ardından hesabınızı oluşturur, Wi-Fi'ye bağlanır ve dosyalarınızı getirirsiniz.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>USB belleği çıkarıp yeniden başlatın. Ardından hesabınızı oluşturup Wi-Fi'ye bağlanırsınız.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>Parolanızı unutursanız diskin kilidini açar. Yalnızca bu kez gösterilir.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, takılı</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>Buraya kaydet</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB bellek bulunamadı</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Wild OS'un bulunduğu bellekten başka bir USB bellek takın, ardından “Yeniden ara” düğmesine basın.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>Kurtarma anahtarınızı bir yere yazdınız.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>Kurtarma anahtarınız USB belleğe kaydedildi.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>Bilgisayar başlarken bir menüden Wild OS'u veya Windows'u seçebilirsiniz.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>Bilgisayar başlarken bir menüden Wild OS'u veya diğer sisteminizi seçebilirsiniz.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>Disk hazırlanırken durdu. Başlangıç menüsüne hiçbir şey eklenmedi.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>Disk parolanızla kilitlenirken durdu. Başlangıç menüsüne hiçbir şey eklenmedi.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>Sistem dosyaları kopyalanırken durdu. Başlangıç menüsüne hiçbir şey eklenmedi.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>Seçimleriniz uygulanırken durdu. Başlangıç menüsüne hiçbir şey eklenmedi.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>Başlangıç menüsü ayarlanırken durdu.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>Ne ters gitti</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>Ne denenebilir</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>Farklı bir USB bağlantı noktası kullanın veya belleği başka bir bilgisayarda yeniden hazırlayın, ardından baştan başlayın.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>Baştan başlayın. Aynı yerde durursa wildos.io adresinden yardım isteyin ve günlüğü gönderin.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>Tüm ayrıntılar</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>Bu oturumun kişisel klasörüne installation.log olarak kaydedildi.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>Günlük, kurulum programının ne yaptığını adım adım gösterir.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>Günlüğü aç</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Lisans kabul edilmedi</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS yalnızca ilk sayfadaki kutu işaretlendikten sonra yüklenir. Bu bilgisayarda hiçbir şey değiştirilmedi.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Kurtarma anahtarı eklenemedi</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Kurulum programı, anahtarı ekleyemeden önce disk parolasını veya kurtarma anahtarını kaybetti.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Kurulum programı, anahtarın ekleneceği şifreli bir bölüm bulamadı.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup onu şuraya ekleyemedi: {}: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Wild OS'u yükle</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>Sistem Yükleyicisi</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>Wild OS'u bu bilgisayara yükle</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>yükle;yükleyici;kur;kurulum;calamares;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>Düzen ara</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>“%1” ile eşleşen düzen yok</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>Dilinizi ve klavyenizi seçin</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS bunları şu andan itibaren ve yüklendikten sonra kullanır.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Dil</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>Dil ara</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>“%1” ile eşleşen dil yok</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>Klavye</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>Tuşlarınızı deneyin</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>Birkaç harf ve simge yazın, örneğin %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>Disk parolanız bu klavyeyle yazılır, bu yüzden parolada kullandığınız simgeleri deneyin.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>Özgür yazılım, garantisiz</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>Kullanın, kopyalayın, değiştirin ve paylaşın</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>Olduğu gibi, garantisiz sunulur</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Hiç kimse Wild OS'un bu bilgisayarda çalışacağına, belirli bir işe uygun olacağına veya hatasız olacağına söz vermez.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>Onu yapanlar sorumlu değildir</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>Devam etmeden önce yedekleyin</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>Kurulum diskinizi değiştirir. Kaybetmeyi göze alamayacağınız her şeyi önce güvenli bir yere kopyalayın.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>Lisansın tamamını oku</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS ücretsiz ve açık kaynaklıdır. Yüklemeden önce bunun ne anlama geldiğini okuyun.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>GNU General Public License sürüm 3 veya üzeri ile yayımlanır. Ücret yok, hesap yok.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>Dosyalar veya çalışmalar kaybolursa ya da bir bilgisayar başlamazsa, yasaların izin verdiği ölçüde proje ve katkıda bulunanlar sorumlu değildir.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Wild OS'un garantisiz sunulduğunu ve riski bana ait olmak üzere yüklediğimi kabul ediyorum.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>Diğer yazılımların kendi koşulları geçerlidir: Brave, donanım sürücüleri ve Store'dan eklediğiniz her şey. Windows programları için kendi Windows lisansınız ve Microsoft'un koşulları gerekir.</translation>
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
            <translation>Posta ve Takvim</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>Notlar</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>Kurulumunuz</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows programları</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>Oyunlar</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>Uygulamalar</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>Gerçek bir Windows kopyası siz görmeden çalışır. Programları, diğer uygulamalar gibi Başlat'ta görünür.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>Oyunlarınızın nereden geldiğini seçin. Wild OS seçtiklerinizi yükler ve gerekenleri açar.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Windows programlarını çalıştırmak istiyor musunuz?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>Bu bilgisayarda %1 GB bellek var, bunun için ise 8 GB gerekiyor; bu yüzden burada açılamaz.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>Oyun oynamak istiyor musunuz?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>Bu bilgisayarı Steam için hazırlar. Çoğu Windows oyunu burada Windows olmadan çalışır.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>Ben seçeyim</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>Hangi tarayıcıyı istiyorsunuz?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wild OS nasıl çalışsın?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>Tam deneyim</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>Cam efekti, animasyonlar ve pencere öğeleri, hız için ayarlanmış. En iyi 8 GB veya daha fazla bellekle çalışır.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>Düşük bellek kullanımı</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>Arka planda daha az şey çalışır, boştayken bellek sıkıştırılır. Eski bilgisayarlar için en iyisi.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>Bu bilgisayar bunu yapabilir mi?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>Bellek</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>Bu bilgisayarda %1 GB var. 8 GB gerekiyor.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>Sanallaştırma</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>Açık.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>Bu bilgisayarın üretici yazılımında kapalı. Önce açılması gerekir, bu da bir dakika sürer.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows lisansı</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>Bu bilgisayar Windows 11 Pro ile geldi, bu yüzden kendi lisansı kullanılır. Satın almanız gereken bir şey yok.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Bu bilgisayar Windows Home ile geldi. Kurulum sırasında sizden bir Windows 11 Pro anahtarı istenecek.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Bu bilgisayar bir Windows lisansıyla geldi, bu yüzden o kullanılır. Lisans Windows Home içinse kurulum sırasında sizden bir Windows 11 Pro anahtarı istenecek.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>Seçimleriniz</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windows'un kullanabileceği bellek</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Yalnızca bir Windows programı açıkken</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>Ne zaman kurulsun</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>Arka planda yaklaşık 35 dakika. Bu sırada bilgisayarı kullanabilirsiniz</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>Yüklemeden hemen sonra</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>Daha sonra başlatacağım</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>%1 için Microsoft'un lisans koşullarını kabul ediyorum</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>En büyük mağaza. Oradaki çoğu Windows oyunu burada olduğu gibi çalışır.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games ve GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Heroic uygulamasıyla ikisi de tek yerde.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>Modern yöntemle başlatıldı</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>Eski yöntemle başlatıldı</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>Bu kurulum programı UEFI modunda başlatıldı.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>Güvenli Önyükleme</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>Kapalı. Wild OS, yüklemeden sonra açmanız için size adım adım yol gösterir.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>Güvenlik yongası</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>Bu bilgisayarda TPM 2.0 yongası var.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>Bu oyunlar TPM 2.0 yongası gerektirir ve bu bilgisayarda yok.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>Hayır</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>Evet</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>Belgeler</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>Elektronik tablolar</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>Sunular</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>E-posta, etkinlikler, kişiler ve görevler</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>Hızlı notlar ve listeler</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>Beş soru. Her yanıt sonra Ayarlar'da değiştirilebilir.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>İstemediğiniz her şeyi kapatın. Hepsi Store'da kalır.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Microsoft Office gibi. Arka planda gerçek bir Windows kopyası kullanılır. Diskte 45 GB yer ve bir Windows 11 Pro lisansı gerekir.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Wild OS ofis uygulamalarını ister misiniz?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, Posta ve Takvim ile Notlar. Müzik, Videolar, PDF ve Yakala her durumda gelir.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Tümü</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>Yok</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave yerleşik olarak gelir, reklamları ve izleyicileri engeller.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1 ilk kez oturum açtığınızda yüklenir ve varsayılan tarayıcınız olur.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>Bu bilgisayarda bulunamadı. Kurulum sırasında sizden bir Windows 11 Pro anahtarı istenecek.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Microsoft'un koşullarını oku</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>Hile önleme kullanan çevrimiçi oyunlar</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>Bazıları yalnızca kurcalanmadığını kanıtlayabilen bir bilgisayarda başlar. Bu, bilgisayarı onlara hazırlar.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>Bu bilgisayar hile önlemeyi destekliyor mu?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>Hile önleme eski modda hiçbir zaman çalışmaz. Önce kurulum programını UEFI modunda yeniden başlatın.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steam'in ve birçok oyunun gerektirdiği 32 bit desteği sizin için açılır.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>Diski hazırla</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>Disk hazırlanıyor</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>Şifreleme</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>Disk parolanızla kilitleniyor</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>Sistem dosyaları</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>Sistem dosyaları kopyalanıyor</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>Ayarlar</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>Başlangıç menüsü</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>Başlangıç menüsü ayarlanıyor</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>Bu adım hâlâ sürüyor. Bazı bilgisayarlarda burası birkaç dakika alır.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>Bu adım hâlâ sürüyor, şu ana kadar %n dakika geçti. Bazı bilgisayarlarda burası birkaç dakika alır.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Wild OS yükleniyor</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>Bu yaklaşık 10 dakika sürer. Çalışır durumda bırakıp sonra geri gelebilirsiniz.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>Tamamlanıyor</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>Kalan süre hesaplanıyor</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>Yaklaşık bir dakika kaldı</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>Yaklaşık %n dakika kaldı</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>Kurulum ilerlemesi</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>Kapalı</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>Bitti</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>Şimdi</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>Son</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>Sıradaki</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>Diliniz, klavyeniz ve seçimleriniz uygulanıyor</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>Her şey burada başlar</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Windows tuşuna basın ve yazın. Başlat bu bilgisayardaki uygulamaları, dosyaları ve ayarları bulur; yazdığınız hiçbir şey bu bilgisayardan çıkmaz.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>Yerleşik posta ve takvim</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>E-posta hesaplarınızı bir kez ekleyin, iletileriniz, etkinlikleriniz ve kişileriniz bir arada olsun.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>Elinizdeki dosyaları açın</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write ve Slides; Excel, Word ve PowerPoint dosyalarını açar ve kaydeder.</translation>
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
            <translation>Yüklemeye hazır</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1 GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, şifreli değil</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>Konum</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>Diğer sistem</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>Silinecek</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>Hiçbir şey</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>Bu diskteki her şey</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>Değiştir</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>Hile önleme</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows programları</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 ve 5 ofis uygulamasından %2 tanesi</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>İçerik</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>Oturum açınca</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, arka planda kurulur</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>Kurulacak başka bir şey yok</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>Bu, diskinizde herhangi bir şey değişmeden önceki son adımdır.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, ofis uygulamaları olmadan</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 ve tüm ofis uygulamaları</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, düşük bellek kullanımı</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, tam deneyim</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Windows'un yanına, Windows %1 boyutuna küçülür</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>Diğer sistemin yanına, o sistem %1 boyutuna küçülür</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>Şunun yerine: %1</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Windows'un yerine</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>Diskin tamamı</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>Ayarladığınız bölümler</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, şifreli</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Windows ile tüm dosyaları ve programları dahil.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>Diğer sistem ve tüm dosyaları dahil.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>Dil</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, %2 klavye</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>Yaklaşık 10 dakika sürer. Bilgisayarı prize takılı tutun.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>Bu bilgisayar denetleniyor.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>Wild OS bu bilgisayara yüklenemiyor</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>Bu bilgisayar</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Wild OS'un Windows'un yanında yer alabilmesi için Windows'ta bir şeyin değişmesi gerekiyor. Windows'un yerine yüklemek için değişiklik gerekmez.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Wild OS'un Windows'un yanında yer alabilmesi için Windows'ta iki şeyin değişmesi gerekiyor. Windows'un yerine yüklemek için ikisi de gerekmez.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Wild OS'un Windows'un yanında yer alabilmesi için Windows'ta üç şeyin değişmesi gerekiyor. Windows'un yerine yüklemek için hiçbiri gerekmez.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>Bir şeyle ilgilenmeniz gerekiyor.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Her şey Wild OS için hazır.</translation>
        </message>
    </context>
</TS>
