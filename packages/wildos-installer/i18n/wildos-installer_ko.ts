<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ko">
    <context>
        <name>Calamares::ViewManager</name>
        <message>
            <source>Cancel Installation?</source>
            <comment>@title</comment>
            <extracomment>Wild OS says "Close the installer?" instead. Translate that, not the text above.</extracomment>
            <translation>설치 관리자를 닫으시겠습니까?</translation>
        </message>
        <message>
            <source>Do you really want to cancel the current install process?
The installer will quit and all changes will be lost.</source>
            <extracomment>Wild OS says "Nothing you chose here is kept, and your disk stays as it is." instead. Translate that, not the text above.</extracomment>
            <translation>여기서 선택한 내용은 저장되지 않으며 디스크는 지금 상태 그대로 유지됩니다.</translation>
        </message>
        <message>
            <source>Error</source>
            <comment>@title</comment>
            <translation>오류</translation>
        </message>
        <message>
            <source>Installation Failed</source>
            <comment>@title</comment>
            <translation>설치 실패</translation>
        </message>
    </context>
    <context>
        <name>ChoicePage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>%1 is already installed on this disk. Installing it again replaces it, and everything else on the disk.</source>
            <translation>%1가 이미 이 디스크에 설치되어 있습니다. 다시 설치하면 이를 포함하여 디스크의 모든 내용이 대체됩니다.</translation>
        </message>
        <message>
            <source>Bootloader location:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Install the boot loader on:" instead. Translate that, not the text above.</extracomment>
            <translation>부트 로더 설치 위치:</translation>
        </message>
        <message>
            <source>EFI system partition:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Start-up partition:" instead. Translate that, not the text above.</extracomment>
            <translation>시작 파티션:</translation>
        </message>
        <message>
            <source>No swap</source>
            <comment>@label</comment>
            <translation>스왑 없음</translation>
        </message>
        <message>
            <source>Replace %1 with %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1을(를) %2로 바꾸기</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>파티션 바꾸기</translation>
        </message>
        <message>
            <source>Select storage de&amp;vice:</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "&amp;Disk" instead. Translate that, not the text above.</extracomment>
            <translation>디스크(&amp;D)</translation>
        </message>
        <message>
            <source>Swap to file</source>
            <comment>@label</comment>
            <extracomment>Wild OS says "Swap file" instead. Translate that, not the text above.</extracomment>
            <translation>스왑 파일</translation>
        </message>
        <message>
            <source>This storage device already has an operating system on it, but the partition table &lt;strong&gt;%1&lt;/strong&gt; is different from the needed &lt;strong&gt;%2&lt;/strong&gt;.&lt;br/&gt;</source>
            <translation>이 스토리지 장치에는 이미 운영 체제가 설치되어 있으나 &lt;strong&gt;%1&lt;/strong&gt; 파티션 테이블이 필요로 하는 &lt;strong&gt;%2&lt;/strong&gt;와 다릅니다.&lt;br/&gt;</translation>
        </message>
        <message>
            <source>This storage device has one of its partitions &lt;strong&gt;mounted&lt;/strong&gt;.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;Part of this disk is in use by the live session, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;이 디스크의 일부를 라이브 세션에서 사용 중이므로 Wild OS가 변경할 수 없습니다. 다른 디스크를 선택하세요.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>This storage device is a part of an &lt;strong&gt;inactive RAID&lt;/strong&gt; device.</source>
            <comment>@info</comment>
            <extracomment>Wild OS says "&lt;span style="font-size:14px; color:#c9cdd8;"&gt;This disk belongs to a RAID set that is not running, so Wild OS cannot change it. Pick another disk.&lt;/span&gt;" instead. Translate that, not the text above.</extracomment>
            <translation>&lt;span style="font-size:14px; color:#c9cdd8;"&gt;이 디스크는 실행 중이 아닌 RAID 세트에 속해 있으므로 Wild OS가 변경할 수 없습니다. 다른 디스크를 선택하세요.&lt;/span&gt;</translation>
        </message>
        <message>
            <source>We found %1 on this computer, but %2 cannot make room beside it. It may be short of free space, or locked with BitLocker.</source>
            <translation>이 컴퓨터에서 %1을(를) 찾았지만 그 옆에 %2를 설치할 공간을 만들 수 없습니다. 여유 공간이 부족하거나 BitLocker로 잠겨 있을 수 있습니다.</translation>
        </message>
        <message>
            <source>We found other systems on this computer, but %1 cannot make room beside them.</source>
            <translation>이 컴퓨터에서 다른 시스템을 찾았지만 그 옆에 %1를 설치할 공간을 만들 수 없습니다.</translation>
        </message>
        <message>
            <source>Where should %1 go?</source>
            <translation>%1를 어디에 설치하시겠습니까?</translation>
        </message>
        <message>
            <source>another system</source>
            <extracomment>Takes the place of a name such as Windows in "Keep %1 and add %2", "Replace %1 with %2" and "We found %1 on this computer".</extracomment>
            <translation>다른 시스템</translation>
        </message>
        <message>
            <source>%1 and Windows programs need %2. Give %1 more room, or turn Windows programs off in Your setup.</source>
            <translation>%1 및 Windows 프로그램에는 %2가 필요합니다. %1에 공간을 더 주거나 "내 설정"에서 Windows 프로그램을 끄세요.</translation>
        </message>
        <message>
            <source>%1 and every file on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data".</extracomment>
            <translation>%1 및 그 안의 모든 파일이 지워집니다.</translation>
        </message>
        <message>
            <source>%1 and the %2 of files on it are erased.</source>
            <extracomment>%1 is the name of a partition such as "Data", %2 a size.</extracomment>
            <translation>%1 및 그 안의 파일 %2가 지워집니다.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself and Windows programs, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1 및 Windows 프로그램에 %2, 내 파일에 %3가 할당됩니다.</translation>
        </message>
        <message>
            <source>%1 gets %2 for itself, and %3 for your files.</source>
            <extracomment>%1 is Wild OS, %2 and %3 are sizes.</extracomment>
            <translation>%1에 %2, 내 파일에 %3가 할당됩니다.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. %2 and every file on it are erased.</source>
            <extracomment>%1 is Wild OS, %2 the other system (Windows).</extracomment>
            <translation>%1에서 디스크 전체를 사용합니다. %2 및 그 안의 모든 파일이 지워집니다.</translation>
        </message>
        <message>
            <source>%1 gets the whole disk. The other systems and every file on them are erased.</source>
            <translation>%1에서 디스크 전체를 사용합니다. 다른 시스템과 그 안의 모든 파일이 지워집니다.</translation>
        </message>
        <message>
            <source>%1 keeps %2 and uses %3 today.</source>
            <extracomment>%1 is the other system (Windows), %2 and %3 are sizes.</extracomment>
            <translation>%1에는 %2가 유지되며 현재 %3를 사용 중입니다.</translation>
        </message>
        <message>
            <source>%1 needs %2. Give it more room.</source>
            <translation>%1에는 %2가 필요합니다. 공간을 더 주세요.</translation>
        </message>
        <message>
            <source>Choose partitions and what each is for. For experienced users.</source>
            <translation>파티션과 각 파티션의 용도를 선택합니다. 숙련된 사용자용입니다.</translation>
        </message>
        <message>
            <source>Copy anything you want to keep first.</source>
            <translation>보관할 내용은 먼저 복사하세요.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased, the %1 already on it and your files included.</source>
            <translation>이미 설치된 %1 및 내 파일을 포함하여 디스크의 모든 내용이 지워집니다.</translation>
        </message>
        <message>
            <source>Everything on the disk is erased.</source>
            <translation>디스크의 모든 내용이 지워집니다.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and every file and program on it. Copy anything you want to keep first.</source>
            <translation>%1 및 그 안의 모든 파일과 프로그램을 포함하여 이 디스크의 모든 내용이 지워집니다. 보관할 내용은 먼저 복사하세요.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased, including %1 and the %2 of files and programs on it. Copy anything you want to keep first.</source>
            <translation>%1 및 그 안의 파일과 프로그램 %2를 포함하여 이 디스크의 모든 내용이 지워집니다. 보관할 내용은 먼저 복사하세요.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased.</source>
            <translation>이 디스크의 모든 내용이 지워집니다.</translation>
        </message>
        <message>
            <source>Everything on this disk is erased. Copy anything you want to keep first.</source>
            <translation>이 디스크의 모든 내용이 지워집니다. 보관할 내용은 먼저 복사하세요.</translation>
        </message>
        <message>
            <source>Half each</source>
            <extracomment>Both systems get half of the disk. One of three choices side by side, so keep it short.</extracomment>
            <translation>절반씩</translation>
        </message>
        <message>
            <source>How much should %1 get?</source>
            <translation>%1에 공간을 얼마나 할당하시겠습니까?</translation>
        </message>
        <message>
            <source>In use right now. Eject it in Files, then start the installer again.</source>
            <translation>지금 사용 중입니다. 파일에서 꺼낸 다음 설치 프로그램을 다시 시작하세요.</translation>
        </message>
        <message>
            <source>It is one piece of a larger volume.</source>
            <extracomment>Why a partition of an LVM or RAID volume cannot be picked.</extracomment>
            <translation>더 큰 볼륨의 일부입니다.</translation>
        </message>
        <message>
            <source>Keep %1 and add %2</source>
            <extracomment>%1 is the other system (Windows), %2 is Wild OS.</extracomment>
            <translation>%1를 유지하고 %2 추가</translation>
        </message>
        <message>
            <source>Keep the other systems and add %1</source>
            <translation>다른 시스템을 유지하고 %1 추가</translation>
        </message>
        <message>
            <source>Not available until Windows has 40 GB free. See This PC.</source>
            <translation>Windows에 여유 공간이 40GB가 될 때까지 사용할 수 없습니다. "이 PC"를 참조하세요.</translation>
        </message>
        <message>
            <source>Not available until the Windows settings on This PC are changed.</source>
            <translation>"이 PC"에 표시된 Windows 설정을 변경할 때까지 사용할 수 없습니다.</translation>
        </message>
        <message>
            <source>Nothing else on this disk is erased.</source>
            <translation>이 디스크의 다른 내용은 지워지지 않습니다.</translation>
        </message>
        <message>
            <source>Nothing is erased.</source>
            <translation>아무것도 지워지지 않습니다.</translation>
        </message>
        <message>
            <source>Recommended, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>추천, %1</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>디스크 직접 설정</translation>
        </message>
        <message>
            <source>Smallest, %1</source>
            <extracomment>%1 is a size. One of three choices side by side, so keep it short.</extracomment>
            <translation>최소, %1</translation>
        </message>
        <message>
            <source>The systems on this disk start from it.</source>
            <extracomment>Why the EFI partition cannot be picked.</extracomment>
            <translation>이 디스크의 시스템이 여기에서 시작됩니다.</translation>
        </message>
        <message>
            <source>These can't be replaced</source>
            <extracomment>Above the partitions that cannot be picked, each with its reason.</extracomment>
            <translation>바꿀 수 없는 파티션</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>이 PC에는 %1 디스크가 하나 있으며 %2 시스템이 설치되어 있습니다.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with no other system on it.</source>
            <translation>이 PC에는 %1 디스크가 하나 있으며 다른 시스템은 없습니다.</translation>
        </message>
        <message>
            <source>This PC has one %1 disk with other systems on it.</source>
            <translation>이 PC에는 %1 디스크가 하나 있으며 다른 시스템이 있습니다.</translation>
        </message>
        <message>
            <source>This is a %1 disk with %2 on it.</source>
            <extracomment>%1 is a size, %2 the other system (Windows).</extracomment>
            <translation>이 디스크는 %1 디스크이며 %2 시스템이 설치되어 있습니다.</translation>
        </message>
        <message>
            <source>This is a %1 disk with no other system on it.</source>
            <translation>이 디스크는 %1 디스크이며 다른 시스템은 없습니다.</translation>
        </message>
        <message>
            <source>This is a %1 disk with other systems on it.</source>
            <translation>이 디스크는 %1 디스크이며 다른 시스템이 있습니다.</translation>
        </message>
        <message>
            <source>This older kind of disk (MBR) has no room for the extra partitions %1 needs.</source>
            <translation>이 오래된 방식의 디스크(MBR)에는 %1에 필요한 추가 파티션을 둘 자리가 없습니다.</translation>
        </message>
        <message>
            <source>Too small. %1 needs %2.</source>
            <extracomment>Why a partition cannot be picked. %1 is Wild OS, %2 a size.</extracomment>
            <translation>너무 작습니다. %1에는 %2가 필요합니다.</translation>
        </message>
        <message>
            <source>Use the whole disk</source>
            <translation>디스크 전체 사용</translation>
        </message>
        <message>
            <source>Which partition should %1 replace?</source>
            <translation>%1을(를) 어느 파티션 대신 설치할까요?</translation>
        </message>
        <message>
            <source>You pick the partition. It is erased, %1 goes in its place and the others stay.</source>
            <translation>파티션을 선택하면 그 파티션이 지워지고 그 자리에 %1이(가) 설치됩니다. 나머지는 그대로 남습니다.</translation>
        </message>
        <message>
            <source>You pick which to use each time the PC starts. Nothing is erased.</source>
            <translation>PC를 시작할 때마다 어느 것을 사용할지 선택합니다. 아무것도 지워지지 않습니다.</translation>
        </message>
    </context>
    <context>
        <name>Config</name>
        <message>
            <source>This computer does not satisfy the minimum requirements for installing %1.&lt;br/&gt;Installation cannot continue.</source>
            <translation>이 컴퓨터는 %1 설치를 위한 최소 요구 사항을 충족하지 않습니다. &lt;br/&gt;설치를 계속할 수 없습니다.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionJob</name>
        <message>
            <source>The installer failed to create partition on disk '%1'.</source>
            <comment>@info</comment>
            <translation>설치 관리자가 디스크 '%1'에 파티션을 생성하지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>CreatePartitionTableJob</name>
        <message>
            <source>The installer failed to create a partition table on %1.</source>
            <translation>설치 관리자가 %1에 파티션 테이블을 만들지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>DeletePartitionJob</name>
        <message>
            <source>The installer failed to delete partition %1.</source>
            <translation>설치 관리자가 %1 파티션을 지우지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>DiskEditorPage</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>%1 MB</source>
            <extracomment>A size. MB as people write it: Mo in French, for instance.</extracomment>
            <translation>%1MB</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is a file system such as Btrfs.</extracomment>
            <translation>%1, 암호화됨</translation>
        </message>
        <message>
            <source>&lt;b&gt;No room for a start-up partition.&lt;/b&gt; This disk already has four main partitions. Delete one, or use a partition inside its extended partition.</source>
            <translation>&lt;b&gt;시작 파티션을 만들 자리가 없습니다.&lt;/b&gt; 이 디스크에는 이미 주 파티션이 4개 있습니다. 하나를 삭제하거나 확장 파티션 안에 있는 파티션을 사용하세요.</translation>
        </message>
        <message>
            <source>&lt;b&gt;Will erase: %1.&lt;/b&gt;</source>
            <extracomment>%1 is a list of partitions by name, such as "Windows (C:), Windows data".</extracomment>
            <translation>&lt;b&gt;지울 항목: %1.&lt;/b&gt;</translation>
        </message>
        <message>
            <source>Add partition</source>
            <translation>파티션 추가</translation>
        </message>
        <message>
            <source>BIOS start-up area</source>
            <translation>BIOS 시작 영역</translation>
        </message>
        <message>
            <source>Choose what it is for</source>
            <translation>용도 선택</translation>
        </message>
        <message>
            <source>Delete</source>
            <translation>삭제</translation>
        </message>
        <message>
            <source>Don't use</source>
            <extracomment>A role for a partition: Wild OS leaves it out.</extracomment>
            <translation>사용 안 함</translation>
        </message>
        <message>
            <source>EFI start-up files</source>
            <translation>EFI 시작 파일</translation>
        </message>
        <message>
            <source>EFI system</source>
            <translation>EFI 시스템</translation>
        </message>
        <message>
            <source>Encrypt</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>암호화</translation>
        </message>
        <message>
            <source>Erase and format</source>
            <extracomment>A switch, beside a partition.</extracomment>
            <translation>지우고 포맷</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition on this BIOS computer. The start-up program keeps a part of itself here.</source>
            <translation>이 BIOS 컴퓨터에서 Wild OS 시스템 파티션과 함께 만들어집니다. 시작 프로그램의 일부가 여기에 저장됩니다.</translation>
        </message>
        <message>
            <source>Made with the Wild OS system partition. It holds what the computer needs before the disk password is typed, so it is never encrypted.</source>
            <translation>Wild OS 시스템 파티션과 함께 만들어집니다. 디스크 암호를 입력하기 전에 컴퓨터에 필요한 내용이 들어 있으므로 암호화되지 않습니다.</translation>
        </message>
        <message>
            <source>Needed for a new partition</source>
            <translation>새 파티션에 필요함</translation>
        </message>
        <message>
            <source>New partition</source>
            <translation>새 파티션</translation>
        </message>
        <message>
            <source>Other partition (%1)</source>
            <extracomment>%1 is a file system such as ext4.</extracomment>
            <translation>기타 파티션(%1)</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>디스크 직접 설정</translation>
        </message>
        <message>
            <source>Shared with Windows</source>
            <translation>Windows와 공유</translation>
        </message>
        <message>
            <source>Size</source>
            <translation>크기</translation>
        </message>
        <message>
            <source>Swap</source>
            <extracomment>The disk space used when memory is full. What Linux calls swap in your language.</extracomment>
            <translation>스왑</translation>
        </message>
        <message>
            <source>Undo all changes</source>
            <translation>모든 변경 내용 실행 취소</translation>
        </message>
        <message>
            <source>Uses the same password as the system</source>
            <translation>시스템과 같은 암호를 사용합니다</translation>
        </message>
        <message>
            <source>Wild OS start-up files</source>
            <translation>Wild OS 시작 파일</translation>
        </message>
        <message>
            <source>Wild OS system</source>
            <translation>Wild OS 시스템</translation>
        </message>
        <message numerus="yes">
            <source>Will create %n new partition(s).</source>
            <translation>
                <numerusform>새 파티션 %n개를 만듭니다.</numerusform>
            </translation>
        </message>
        <message>
            <source>Windows (C:)</source>
            <translation>Windows(C:)</translation>
        </message>
        <message>
            <source>Windows and Wild OS both start from here. Wild OS adds its own start-up entry and changes nothing else.</source>
            <translation>Windows와 Wild OS가 모두 여기에서 시작됩니다. Wild OS는 자체 시작 항목만 추가하고 다른 것은 변경하지 않습니다.</translation>
        </message>
        <message>
            <source>Windows and its files stay as they are.</source>
            <translation>Windows와 Windows 파일은 그대로 유지됩니다.</translation>
        </message>
        <message>
            <source>Windows data</source>
            <translation>Windows 데이터</translation>
        </message>
        <message>
            <source>Windows recovery</source>
            <translation>Windows 복구</translation>
        </message>
        <message>
            <source>Windows reserved</source>
            <translation>Windows 예약됨</translation>
        </message>
        <message>
            <source>Windows start-up files</source>
            <translation>Windows 시작 파일</translation>
        </message>
        <message>
            <source>Wipes what is on it and starts afresh</source>
            <translation>안에 있는 내용을 지우고 새로 시작합니다</translation>
        </message>
        <message>
            <source>Your files (Home)</source>
            <translation>내 파일(홈)</translation>
        </message>
        <message>
            <source>for starting from GPT on BIOS computers</source>
            <translation>BIOS 컴퓨터에서 GPT로 시작하는 데 사용</translation>
        </message>
        <message>
            <source>mounted at %1</source>
            <extracomment>%1 is a folder such as /home.</extracomment>
            <translation>%1에 탑재됨</translation>
        </message>
        <message>
            <source>no file system Wild OS knows</source>
            <translation>Wild OS가 인식하는 파일 시스템 없음</translation>
        </message>
        <message>
            <source>not formatted yet</source>
            <extracomment>Of a partition.</extracomment>
            <translation>아직 포맷되지 않음</translation>
        </message>
        <message>
            <source>used when memory is full</source>
            <translation>메모리가 가득 차면 사용</translation>
        </message>
        <message>
            <source>used when memory is full, encrypted</source>
            <translation>메모리가 가득 차면 사용, 암호화됨</translation>
        </message>
        <message>
            <source>%1 used</source>
            <extracomment>%1 is a size. How full a part of the disk is.</extracomment>
            <translation>%1 사용됨</translation>
        </message>
        <message>
            <source>%1, %2</source>
            <extracomment>%1 is the size of a part of the disk, %2 what is on it, such as "NTFS, encrypted" or "148 GB used".</extracomment>
            <translation>%1, %2</translation>
        </message>
        <message>
            <source>Choose what each part of the disk is for.</source>
            <translation>디스크 각 부분의 용도를 선택하세요.</translation>
        </message>
        <message>
            <source>Choose what the new partition is for.</source>
            <translation>새 파티션의 용도를 선택하세요.</translation>
        </message>
        <message>
            <source>Free space</source>
            <translation>여유 공간</translation>
        </message>
        <message>
            <source>Keep as it is</source>
            <extracomment>On a part of the disk this install leaves alone.</extracomment>
            <translation>그대로 유지</translation>
        </message>
        <message>
            <source>New</source>
            <extracomment>On a partition that this install will make.</extracomment>
            <translation>새로 만듦</translation>
        </message>
        <message>
            <source>Pick one part of the disk for the Wild OS system.</source>
            <translation>Wild OS 시스템에 사용할 디스크 부분을 하나 선택하세요.</translation>
        </message>
        <message>
            <source>Size in GB</source>
            <translation>크기(GB)</translation>
        </message>
        <message>
            <source>Use %1 for</source>
            <extracomment>The name of a menu, for a screen reader. %1 is a part of the disk such as Free space.</extracomment>
            <translation>%1 용도</translation>
        </message>
        <message>
            <source>Wild OS wants %1 for its system. This works, but it may fill up.</source>
            <translation>Wild OS 시스템에는 %1가 권장됩니다. 이대로도 작동하지만 가득 찰 수 있습니다.</translation>
        </message>
        <message numerus="yes">
            <source>Will erase nothing, and create %n new partition(s).</source>
            <translation>
                <numerusform>아무것도 지우지 않고 새 파티션 %n개를 만듭니다.</numerusform>
            </translation>
        </message>
        <message>
            <source>Will erase nothing.</source>
            <translation>아무것도 지우지 않습니다.</translation>
        </message>
        <message>
            <source>Windows and its files. To make room beside it, go back and choose Keep Windows and add Wild OS, or delete it here to erase it.</source>
            <translation>Windows와 Windows 파일입니다. 그 옆에 공간을 만들려면 뒤로 돌아가 "Windows를 유지하고 Wild OS 추가"를 선택하세요. 여기에서 삭제하면 지워집니다.</translation>
        </message>
    </context>
    <context>
        <name>FormatPartitionJob</name>
        <message>
            <source>The installer failed to format partition %1 on disk '%2'.</source>
            <translation>설치 관리자가 '%2' 디스크에 있는 %1 파티션을 포맷하지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>GeneralRequirements</name>
        <message>
            <source>The installer is not running with administrator rights.</source>
            <translation>설치 관리자가 관리자 권한으로 동작하고 있지 않습니다.</translation>
        </message>
        <message>
            <source>The system does not have enough working memory. At least %1 GiB is required.</source>
            <translation>시스템에 충분한 작동 메모리가 없습니다. %1 GiB 이상이 필요합니다.</translation>
        </message>
        <message>
            <source>There is not enough drive space. At least %1 GiB is required.</source>
            <translation>드라이브 공간이 부족합니다. %1 GiB 이상이 필요합니다.</translation>
        </message>
    </context>
    <context>
        <name>HelpPanel</name>
        <message>
            <source>Help with installing</source>
            <translation>설치 도움말</translation>
        </message>
        <message>
            <source>Installing takes about 10 minutes. Nothing on your disk changes until you press Install on the last step, so you can look around first.</source>
            <translation>설치에는 약 10분이 걸립니다. 마지막 단계에서 "설치"를 누르기 전에는 디스크에서 아무것도 변경되지 않으므로 먼저 둘러볼 수 있습니다.</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>언어 및 키보드</translation>
        </message>
        <message>
            <source>Pick the layout printed on your keys and try it in the box. It matters for the disk password, which you type before anything else loads.</source>
            <translation>키에 인쇄된 레이아웃을 선택하고 입력란에서 시험해 보세요. 다른 무엇보다 먼저 입력하는 디스크 암호에 영향을 주므로 중요합니다.</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>이 PC</translation>
        </message>
        <message>
            <source>Checks this computer. An amber mark is a setting to change in Windows before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>이 컴퓨터를 확인합니다. 주황색 표시는 Wild OS를 Windows와 나란히 설치하기 전에 Windows에서 바꿔야 할 설정입니다. Windows를 대체하는 경우에는 바꿀 필요가 없습니다.</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>내 설정</translation>
        </message>
        <message>
            <source>A few questions about how you will use this PC. Anything you skip can be set up later in Settings.</source>
            <translation>이 PC를 어떻게 사용할지 몇 가지 질문합니다. 건너뛴 항목은 나중에 설정에서 설정할 수 있습니다.</translation>
        </message>
        <message>
            <source>Where to install</source>
            <translation>설치 위치</translation>
        </message>
        <message>
            <source>Keep Windows and share the disk, replace it, or set up partitions yourself.</source>
            <translation>Windows를 유지하고 디스크를 나누어 쓰거나, Windows를 바꾸거나, 파티션을 직접 설정합니다.</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>디스크 암호</translation>
        </message>
        <message>
            <source>Locks everything when the computer is off. The recovery key is a spare way in, in case you forget it.</source>
            <translation>컴퓨터가 꺼져 있을 때 모든 것을 잠급니다. 복구 키는 암호를 잊었을 때를 위한 예비 수단입니다.</translation>
        </message>
        <message>
            <source>Afterwards</source>
            <translation>설치 후</translation>
        </message>
        <message>
            <source>When the computer restarts, Wild OS asks for your region, Wi-Fi and account, and can bring your files across from Windows.</source>
            <translation>컴퓨터가 다시 시작되면 Wild OS에서 지역, Wi-Fi, 계정을 묻습니다. Windows에서 파일을 가져올 수도 있습니다.</translation>
        </message>
        <message>
            <source>Which one is right for me?</source>
            <translation>나에게 맞는 방법은 무엇인가요?</translation>
        </message>
        <message>
            <source>Keep Windows and add Wild OS</source>
            <translation>Windows를 유지하고 Wild OS 추가</translation>
        </message>
        <message>
            <source>Best if you still need Windows now and then. Both stay on the disk, and each time you switch on you pick which one starts. Windows keeps its files, and the space you give Wild OS comes from Windows' free space.</source>
            <translation>아직 가끔 Windows가 필요한 경우에 가장 좋습니다. 둘 다 디스크에 남으며 컴퓨터를 켤 때마다 어느 쪽을 시작할지 선택합니다. Windows의 파일은 유지되고 Wild OS에 할당하는 공간은 Windows의 여유 공간에서 가져옵니다.</translation>
        </message>
        <message>
            <source>Replace Windows with Wild OS</source>
            <translation>Windows를 Wild OS로 대체</translation>
        </message>
        <message>
            <source>Best if you are done with Windows. Everything on the disk is erased, so copy your files to a USB drive or online storage first. Wild OS gets the whole disk.</source>
            <translation>더 이상 Windows를 사용하지 않는 경우에 가장 좋습니다. 디스크의 모든 내용이 지워지므로 먼저 파일을 USB 드라이브나 온라인 저장소에 복사하세요. Wild OS가 디스크 전체를 사용합니다.</translation>
        </message>
        <message>
            <source>Replace a partition</source>
            <translation>파티션 바꾸기</translation>
        </message>
        <message>
            <source>Best if you already made a partition for Wild OS, or want it in place of another system. You pick one partition and only that one is erased. Everything Wild OS needs goes inside it.</source>
            <translation>Wild OS용 파티션을 이미 만들어 두었거나 다른 시스템 대신 설치하려는 경우에 가장 좋습니다. 파티션 하나를 선택하면 그 파티션만 지워집니다. Wild OS에 필요한 것은 모두 그 안에 들어갑니다.</translation>
        </message>
        <message>
            <source>Set up disks yourself</source>
            <translation>디스크 직접 설정</translation>
        </message>
        <message>
            <source>For people who know partitions: decide what each part of the disk is for, its size and whether it is encrypted.</source>
            <translation>파티션을 잘 아는 사용자를 위한 방법입니다. 디스크 각 부분의 용도와 크기, 암호화 여부를 정합니다.</translation>
        </message>
        <message>
            <source>Turning on virtualisation</source>
            <translation>가상화 켜기</translation>
        </message>
        <message>
            <source>Windows programs run in a copy of Windows that needs the processor's virtualisation. It is a setting in the PC's firmware, the menu it shows before anything starts. Turning it on changes nothing else.</source>
            <translation>Windows 프로그램은 프로세서의 가상화 기능이 필요한 별도의 Windows에서 실행됩니다. 가상화는 다른 것이 시작되기 전에 나오는 메뉴인 PC 펌웨어에 있는 설정입니다. 켜도 다른 것은 바뀌지 않습니다.</translation>
        </message>
        <message>
            <source>What it is called</source>
            <translation>설정 이름</translation>
        </message>
        <message>
            <source>Intel VT-x, Intel Virtualization Technology, AMD-V or SVM Mode. It is usually under Advanced, CPU Configuration or Security.</source>
            <translation>Intel VT-x, Intel Virtualization Technology, AMD-V 또는 SVM Mode입니다. 보통 Advanced, CPU Configuration 또는 Security 아래에 있습니다.</translation>
        </message>
        <message>
            <source>Restart the computer. As it starts, press the key it shows for Setup or BIOS: often F2, Delete, F10 or Esc.</source>
            <translation>컴퓨터를 다시 시작하세요. 시작될 때 화면에 표시되는 Setup 또는 BIOS 키를 누르세요. 보통 F2, Delete, F10 또는 Esc입니다.</translation>
        </message>
        <message>
            <source>Find the virtualisation setting and set it to Enabled.</source>
            <translation>가상화 설정을 찾아 Enabled(사용)로 바꾸세요.</translation>
        </message>
        <message>
            <source>Save and exit, usually with F10, and start this installer again.</source>
            <translation>저장하고 종료한 다음(보통 F10) 이 설치 관리자를 다시 시작하세요.</translation>
        </message>
        <message>
            <source>Starting the installer in UEFI mode</source>
            <translation>UEFI 모드로 설치 관리자 시작하기</translation>
        </message>
        <message>
            <source>This installer was started the old way, legacy BIOS mode. Wild OS installs fine like that, but games with anti-cheat need a PC started the modern way, UEFI, with Secure Boot.</source>
            <translation>이 설치 관리자는 예전 방식인 레거시 BIOS 모드로 시작되었습니다. Wild OS는 이대로도 잘 설치되지만, 안티치트를 쓰는 게임에는 최신 방식인 UEFI로 시작하고 Secure Boot를 사용하는 PC가 필요합니다.</translation>
        </message>
        <message>
            <source>Restart the computer with the USB stick in. As it starts, press the key for the boot menu: often F12, F11, F8 or Esc.</source>
            <translation>USB 메모리를 꽂은 채로 컴퓨터를 다시 시작하세요. 시작될 때 부팅 메뉴 키를 누르세요. 보통 F12, F11, F8 또는 Esc입니다.</translation>
        </message>
        <message>
            <source>Pick the USB stick's entry that starts with UEFI.</source>
            <translation>USB 메모리 항목 중 UEFI로 시작하는 것을 선택하세요.</translation>
        </message>
        <message>
            <source>If there is no UEFI entry, open the firmware settings (often F2 or Delete), turn off CSM or Legacy support, save and try again.</source>
            <translation>UEFI 항목이 없으면 펌웨어 설정을 열고(보통 F2 또는 Delete) CSM 또는 Legacy 지원을 끈 다음 저장하고 다시 시도하세요.</translation>
        </message>
        <message>
            <source>Pausing BitLocker in Windows</source>
            <translation>Windows에서 BitLocker 일시 중단</translation>
        </message>
        <message>
            <source>BitLocker is Windows' own drive encryption. While it is on, nothing outside Windows can safely make the Windows drive smaller, which is how Wild OS makes room. Suspending it lasts until Windows next restarts, then Windows turns it back on by itself.</source>
            <translation>BitLocker는 Windows 자체의 드라이브 암호화입니다. 켜져 있는 동안에는 Windows 외부에서 Windows 드라이브를 안전하게 줄일 수 없으며, Wild OS는 이렇게 드라이브를 줄여 공간을 만듭니다. 일시 중단은 Windows가 다음에 다시 시작될 때까지 유지되고, 그 후 Windows가 자동으로 다시 켭니다.</translation>
        </message>
        <message>
            <source>Before you start</source>
            <translation>시작하기 전에</translation>
        </message>
        <message>
            <source>Make sure you know your Microsoft account password or have your BitLocker recovery key. Windows may ask for it.</source>
            <translation>Microsoft 계정 암호를 알고 있거나 BitLocker 복구 키가 있는지 확인하세요. Windows에서 요구할 수 있습니다.</translation>
        </message>
        <message>
            <source>Restart the computer and start Windows.</source>
            <translation>컴퓨터를 다시 시작하고 Windows를 시작하세요.</translation>
        </message>
        <message>
            <source>Open Settings, then Privacy and security, then Device encryption. On some editions, search the Start menu for "Manage BitLocker" instead.</source>
            <translation>"설정"을 열고 "개인 정보 및 보안", "장치 암호화"로 차례로 이동하세요. 일부 버전에서는 시작 메뉴에서 "BitLocker 관리"를 검색하세요.</translation>
        </message>
        <message>
            <source>Choose Suspend protection (or Turn off device encryption) and confirm.</source>
            <translation>"보호 일시 중단"을 선택하거나 "장치 암호화"를 끄고 확인하세요.</translation>
        </message>
        <message>
            <source>Restart from Windows straight back into this installer, then press Check again.</source>
            <translation>Windows에서 바로 이 설치 관리자로 다시 시작한 다음 "다시 확인"을 누르세요.</translation>
        </message>
        <message>
            <source>Turning off Fast Startup in Windows</source>
            <translation>Windows에서 빠른 시작 끄기</translation>
        </message>
        <message>
            <source>Fast Startup is a Windows setting. When you shut down, Windows does not really close: it saves itself to the disk and leaves the Windows drive in use. Changing that drive from another system can then lose or damage files. With Fast Startup off, Windows starts a few seconds slower and shuts down properly.</source>
            <translation>빠른 시작은 Windows 설정입니다. 시스템을 종료해도 Windows는 실제로 닫히지 않고 자체 상태를 디스크에 저장하며 Windows 드라이브를 사용 중인 상태로 둡니다. 이때 다른 시스템에서 그 드라이브를 변경하면 파일이 손실되거나 손상될 수 있습니다. 빠른 시작을 끄면 Windows가 몇 초 더 느리게 시작되지만 제대로 종료됩니다.</translation>
        </message>
        <message>
            <source>Start Windows and open Control Panel, then Hardware and Sound, then Power Options.</source>
            <translation>Windows를 시작하고 "제어판"을 연 다음 "하드웨어 및 소리", "전원 옵션"으로 차례로 이동하세요.</translation>
        </message>
        <message>
            <source>Choose "Choose what the power buttons do" on the left.</source>
            <translation>왼쪽에서 "전원 단추 작동 설정"을 선택하세요.</translation>
        </message>
        <message>
            <source>Choose "Change settings that are currently unavailable".</source>
            <translation>"현재 사용할 수 없는 설정 변경"을 선택하세요.</translation>
        </message>
        <message>
            <source>Untick "Turn on fast startup" and press Save changes.</source>
            <translation>"빠른 시작 켜기"의 선택을 취소하고 "변경 내용 저장"을 누르세요.</translation>
        </message>
        <message>
            <source>Shut down Windows, start this installer again and press Check again.</source>
            <translation>Windows를 종료하고 이 설치 관리자를 다시 시작한 다음 "다시 확인"을 누르세요.</translation>
        </message>
        <message>
            <source>Shutting Windows down fully</source>
            <translation>Windows 완전히 종료하기</translation>
        </message>
        <message>
            <source>Windows did not finish shutting down last time, so its drive is marked as still in use. Shutting it down properly clears that.</source>
            <translation>지난번에 Windows 종료가 끝나지 않아 드라이브가 아직 사용 중으로 표시되어 있습니다. 제대로 종료하면 해결됩니다.</translation>
        </message>
        <message>
            <source>Start Windows and sign in.</source>
            <translation>Windows를 시작하고 로그인하세요.</translation>
        </message>
        <message>
            <source>Hold the Shift key while you choose Shut down in the Start menu.</source>
            <translation>Shift 키를 누른 채로 시작 메뉴에서 "시스템 종료"를 선택하세요.</translation>
        </message>
        <message>
            <source>Start this installer again and press Check again.</source>
            <translation>이 설치 관리자를 다시 시작하고 "다시 확인"을 누르세요.</translation>
        </message>
        <message>
            <source>Making room in Windows</source>
            <translation>Windows에서 공간 확보</translation>
        </message>
        <message>
            <source>Wild OS needs 40 GB, taken from the free space on the Windows drive. Windows keeps what it already uses.</source>
            <translation>Wild OS에는 40GB가 필요하며 Windows 드라이브의 여유 공간에서 가져옵니다. Windows가 이미 사용 중인 공간은 그대로 유지됩니다.</translation>
        </message>
        <message>
            <source>Start Windows and open Settings, then System, then Storage.</source>
            <translation>Windows를 시작하고 "설정"을 연 다음 "시스템", "저장소"로 차례로 이동하세요.</translation>
        </message>
        <message>
            <source>Use Cleanup recommendations, empty the Recycle Bin, and move big files such as videos to another drive.</source>
            <translation>"정리 권장 사항"을 사용하고 휴지통을 비운 다음 비디오처럼 큰 파일을 다른 드라이브로 옮기세요.</translation>
        </message>
        <message>
            <source>When there is at least 45 GB free, start this installer again and press Check again.</source>
            <translation>여유 공간이 45GB 이상이 되면 이 설치 관리자를 다시 시작하고 "다시 확인"을 누르세요.</translation>
        </message>
        <message>
            <source>About the disk password</source>
            <translation>디스크 암호 정보</translation>
        </message>
        <message>
            <source>Wild OS encrypts its part of the disk. Without the disk password or the recovery key, what is on it is unreadable, even to someone who takes the disk out.</source>
            <translation>Wild OS는 디스크에서 자신이 사용하는 부분을 암호화합니다. 디스크 암호나 복구 키가 없으면 디스크를 꺼내 간 사람이라도 내용을 읽을 수 없습니다.</translation>
        </message>
        <message>
            <source>The recovery key</source>
            <translation>복구 키</translation>
        </message>
        <message>
            <source>A second way to unlock the disk. Save it to a USB stick or write it down at the end of the install, and keep it away from this computer.</source>
            <translation>디스크 잠금을 해제하는 두 번째 방법입니다. 설치가 끝날 때 USB 메모리에 저장하거나 적어 두고, 이 컴퓨터와 떨어진 곳에 보관하세요.</translation>
        </message>
        <message>
            <source>Not encrypting</source>
            <translation>암호화하지 않을 경우</translation>
        </message>
        <message>
            <source>Starts a little faster, but anyone who has your computer can read your files.</source>
            <translation>조금 더 빨리 시작되지만 내 컴퓨터를 가진 사람은 누구나 내 파일을 읽을 수 있습니다.</translation>
        </message>
        <message>
            <source>The installer's log</source>
            <translation>설치 관리자 로그</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>닫기</translation>
        </message>
    </context>
    <context>
        <name>Installer</name>
        <message>
            <source>USB drive</source>
            <translation>USB 드라이브</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>That drive could not be opened. Try another one.</source>
            <translation>해당 드라이브를 열 수 없습니다. 다른 드라이브를 사용해 보세요.</translation>
        </message>
        <message>
            <source>Wild OS recovery key</source>
            <translation>Wild OS 복구 키</translation>
        </message>
        <message>
            <source>This unlocks the disk of the computer you installed Wild OS on if its disk password is ever forgotten. Keep it somewhere other than that computer.</source>
            <translation>Wild OS를 설치한 컴퓨터의 디스크 암호를 잊은 경우 이 키로 디스크 잠금을 해제할 수 있습니다. 그 컴퓨터가 아닌 다른 곳에 보관하세요.</translation>
        </message>
        <message>
            <source>The key could not be written to that drive. Try another one.</source>
            <translation>해당 드라이브에 키를 쓸 수 없습니다. 다른 드라이브를 사용해 보세요.</translation>
        </message>
        <message>
            <source>Save a copy of the licence</source>
            <translation>라이선스 사본 저장</translation>
        </message>
        <message>
            <source>Text files (*.txt)</source>
            <translation>텍스트 파일(*.txt)</translation>
        </message>
        <message>
            <source>The licence file could not be read.</source>
            <translation>라이선스 파일을 읽을 수 없습니다.</translation>
        </message>
        <message>
            <source>The licence could not be saved there. Try another folder or drive.</source>
            <translation>해당 위치에 라이선스를 저장할 수 없습니다. 다른 폴더나 드라이브를 사용해 보세요.</translation>
        </message>
    </context>
    <context>
        <name>LicenceWindow</name>
        <message>
            <source>GNU General Public License</source>
            <translation>GNU 일반 공중 사용 허가서</translation>
        </message>
        <message>
            <source>GNU General Public License, version 3</source>
            <translation>GNU 일반 공중 사용 허가서, 버전 3</translation>
        </message>
        <message>
            <source>Version 3, 29 June 2007</source>
            <translation>버전 3, 2007년 6월 29일</translation>
        </message>
        <message>
            <source>The full, unchanged text. In English only.</source>
            <translation>변경하지 않은 전문입니다. 영어로만 제공됩니다.</translation>
        </message>
        <message>
            <source>The licence file is missing from this system. The GNU General Public License is at gnu.org/licenses/gpl-3.0.</source>
            <translation>이 시스템에 라이선스 파일이 없습니다. GNU 일반 공중 사용 허가서는 gnu.org/licenses/gpl-3.0에서 볼 수 있습니다.</translation>
        </message>
        <message>
            <source>Sections 15 and 16 cover warranty and liability. A copy is installed with Wild OS.</source>
            <translation>제15조와 제16조에서 보증과 책임을 다룹니다. 사본은 Wild OS와 함께 설치됩니다.</translation>
        </message>
        <message>
            <source>Save a copy</source>
            <translation>사본 저장</translation>
        </message>
        <message>
            <source>Close</source>
            <translation>닫기</translation>
        </message>
    </context>
    <context>
        <name>PartitionSplitterWidget</name>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>Space kept for %1</source>
            <extracomment>The name of a slider, for a screen reader. %1 is the other system (Windows).</extracomment>
            <translation>%1에 남겨 둘 공간</translation>
        </message>
    </context>
    <context>
        <name>PartitionViewStep</name>
        <message>
            <source>Gathering system information…</source>
            <comment>@status</comment>
            <translation>시스템 정보 수집하는 중…</translation>
        </message>
        <message>
            <source>None of the new partitions can be encrypted. Go back and turn off encryption, or make a new Wild OS system partition.</source>
            <comment>@info</comment>
            <translation>새 파티션 중 암호화할 수 있는 것이 없습니다. 뒤로 돌아가 암호화를 끄거나 새 Wild OS 시스템 파티션을 만드세요.</translation>
        </message>
        <message>
            <source>There are no partitions to install on.</source>
            <extracomment>Wild OS says "There is no disk Wild OS can be installed on." instead. Translate that, not the text above.</extracomment>
            <translation>Wild OS를 설치할 수 있는 디스크가 없습니다.</translation>
        </message>
        <message>
            <source>There is no disk password to lock the disk with.</source>
            <comment>@info</comment>
            <translation>디스크를 잠글 디스크 암호가 없습니다.</translation>
        </message>
    </context>
    <context>
        <name>ProcessResult</name>
        <message>
            <source>
Output:
</source>
            <translation>
출력:
</translation>
        </message>
        <message>
            <source>
There was no output from the command.</source>
            <translation>
명령으로부터 아무런 출력이 없습니다.</translation>
        </message>
        <message>
            <source>Bad parameters for process job call.</source>
            <translation>프로세스 작업 호출에 대한 잘못된 매개 변수입니다.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; crashed.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; 명령이 실패했습니다.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to finish in %2 seconds.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; 명령을 %2초 안에 완료하지 못했습니다.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; failed to start.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; 명령을 시작하지 못했습니다.</translation>
        </message>
        <message>
            <source>Command &lt;i&gt;%1&lt;/i&gt; finished with exit code %2.</source>
            <translation>&lt;i&gt;%1&lt;/i&gt; 명령이 종료 코드 %2와 함께 완료되었습니다.</translation>
        </message>
        <message>
            <source>External command crashed.</source>
            <translation>외부 명령이 실패했습니다.</translation>
        </message>
        <message>
            <source>External command failed to finish.</source>
            <translation>외부 명령을 완료하지 못했습니다.</translation>
        </message>
        <message>
            <source>External command failed to start.</source>
            <translation>외부 명령을 시작하지 못했습니다.</translation>
        </message>
        <message>
            <source>External command finished with errors.</source>
            <translation>외부 명령이 오류와 함께 완료되었습니다.</translation>
        </message>
        <message>
            <source>Internal error when starting command.</source>
            <translation>명령을 시작하는 중에 내부 오류가 발생했습니다.</translation>
        </message>
    </context>
    <context>
        <name>QObject</name>
        <message>
            <source>This disk</source>
            <extracomment>Stands in for the name of a disk that has none.</extracomment>
            <translation>이 디스크</translation>
        </message>
    </context>
    <context>
        <name>ResizePartitionJob</name>
        <message>
            <source>The installer failed to resize partition %1 on disk '%2'.</source>
            <translation>설치 관리자가 '%2' 디스크에 있는 %1 파티션의 크기를 조정하지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>SetPartFlagsJob</name>
        <message>
            <source>The installer failed to set flags on partition %1.</source>
            <translation>설치 관리자가 %1 파티션의 플래그를 설정하지 못했습니다.</translation>
        </message>
    </context>
    <context>
        <name>WCheck</name>
        <message>
            <source>Show me how</source>
            <translation>방법 보기</translation>
        </message>
    </context>
    <context>
        <name>calamares-navigation</name>
        <message>
            <source>Nothing on this PC has changed yet.</source>
            <translation>이 PC에서 아직 아무것도 변경되지 않았습니다.</translation>
        </message>
        <message>
            <source>Nothing has changed yet.</source>
            <translation>아직 아무것도 변경되지 않았습니다.</translation>
        </message>
        <message>
            <source>Checking</source>
            <extracomment>On a button, while the computer is being checked.</extracomment>
            <translation>확인 중</translation>
        </message>
        <message>
            <source>Check again</source>
            <translation>다시 확인</translation>
        </message>
        <message>
            <source>Back</source>
            <translation>뒤로</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>설치</translation>
        </message>
        <message>
            <source>Continue</source>
            <translation>계속</translation>
        </message>
        <message>
            <source>Restart now</source>
            <translation>지금 다시 시작</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>설치 관리자 닫기</translation>
        </message>
        <message>
            <source>You can still replace Windows without changing these.</source>
            <translation>이 항목을 바꾸지 않아도 Windows를 대체할 수 있습니다.</translation>
        </message>
        <message>
            <source>Accept Microsoft's terms to set Windows up straight after install.</source>
            <translation>설치 직후 Windows를 바로 설정하려면 Microsoft 약관에 동의하세요.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Windows apps.</source>
            <translation>나중에 하려면 설정의 Windows 앱에 있습니다.</translation>
        </message>
        <message>
            <source>Later, this is in Settings under Gaming.</source>
            <translation>나중에 하려면 설정의 게임에 있습니다.</translation>
        </message>
        <message>
            <source>Later, these are in the Store.</source>
            <translation>나중에 추가하려면 Store에 있습니다.</translation>
        </message>
        <message>
            <source>Nothing changes on your disk until the last step.</source>
            <translation>마지막 단계까지 디스크는 전혀 변경되지 않습니다.</translation>
        </message>
        <message>
            <source>You create your account after the restart.</source>
            <translation>계정은 다시 시작한 후에 만듭니다.</translation>
        </message>
        <message>
            <source>You can leave it running and come back.</source>
            <translation>그대로 두고 나중에 돌아와도 됩니다.</translation>
        </message>
        <message>
            <source>Save the key or write it down to carry on.</source>
            <translation>계속하려면 키를 저장하거나 적어 두세요.</translation>
        </message>
        <message>
            <source>Start over</source>
            <translation>처음부터 다시 시작</translation>
        </message>
        <message>
            <source>Make a new USB stick to carry on.</source>
            <translation>계속하려면 USB 스틱을 새로 만드세요.</translation>
        </message>
    </context>
    <context>
        <name>calamares-sidebar</name>
        <message>
            <source>Where to install</source>
            <translation>설치 위치</translation>
        </message>
        <message>
            <source>Install</source>
            <translation>설치</translation>
        </message>
        <message>
            <source>Install Wild OS</source>
            <translation>Wild OS 설치</translation>
        </message>
        <message>
            <source>Help choosing</source>
            <translation>선택 도움말</translation>
        </message>
        <message>
            <source>Get help</source>
            <translation>도움말 보기</translation>
        </message>
        <message>
            <source>Debug information</source>
            <translation>디버그 정보</translation>
        </message>
        <message>
            <source>Close the installer</source>
            <translation>설치 관리자 닫기</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>내 설정</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 프로그램</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>게임</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>앱</translation>
        </message>
        <message>
            <source>Questions</source>
            <translation>질문</translation>
        </message>
        <message>
            <source>Language and keyboard</source>
            <translation>언어 및 키보드</translation>
        </message>
        <message>
            <source>Terms</source>
            <translation>약관</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>이 PC</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>디스크 암호</translation>
        </message>
    </context>
    <context>
        <name>check-computer</name>
        <message>
            <source>Windows is using BitLocker</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows에서 BitLocker를 사용 중입니다</translation>
        </message>
        <message>
            <source>Windows Fast Startup is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows 빠른 시작이 켜져 있습니다</translation>
        </message>
        <message>
            <source>Secure Boot is on</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>보안 부팅이 켜져 있습니다</translation>
        </message>
        <message>
            <source>Running on battery</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>배터리로 실행 중</translation>
        </message>
        <message>
            <source>Plug the computer in before you install. If the battery runs out halfway, Wild OS will not start.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>설치하기 전에 컴퓨터를 전원에 연결하세요. 도중에 배터리가 떨어지면 Wild OS가 시작되지 않습니다.</translation>
        </message>
        <message>
            <source>Plugged in</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>전원에 연결됨</translation>
        </message>
        <message>
            <source>Windows did not shut down fully</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows가 완전히 종료되지 않았습니다</translation>
        </message>
        <message>
            <source>Enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>공간이 충분합니다</translation>
        </message>
        <message>
            <source>%1 GB free on Windows (C:). Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows(C:)에 %1GB의 여유 공간이 있습니다. Wild OS에는 40GB가 필요합니다.</translation>
        </message>
        <message>
            <source>Secure Boot is off</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>보안 부팅이 꺼져 있습니다</translation>
        </message>
        <message>
            <source>Wild OS works either way. You don't need to change it.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS는 어느 쪽이든 작동합니다. 변경할 필요가 없습니다.</translation>
        </message>
        <message>
            <source>Wild OS installs this way too. There is nothing to change.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS는 이 방식으로도 설치됩니다. 변경할 것이 없습니다.</translation>
        </message>
        <message>
            <source>Windows (C:) is nearly full</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>Windows(C:)가 거의 가득 찼습니다</translation>
        </message>
        <message>
            <source>Windows has %1 GB free. Wild OS needs 40 GB of it to sit alongside Windows.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Windows에 %1GB의 여유 공간이 있습니다. Wild OS를 Windows와 함께 설치하려면 그중 40GB가 필요합니다.</translation>
        </message>
        <message>
            <source>Your %1 GB disk has room. Wild OS needs 40 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>%1GB 디스크에 공간이 충분합니다. Wild OS에는 40GB가 필요합니다.</translation>
        </message>
        <message>
            <source>Not enough space</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>공간이 부족합니다</translation>
        </message>
        <message>
            <source>Wild OS needs a disk of at least 40 GB. The biggest one here has %1 GB.</source>
            <extracomment>A result on the "This PC" page, explained. %1 is a number.</extracomment>
            <translation>Wild OS에는 40GB 이상의 디스크가 필요합니다. 이 컴퓨터에서 가장 큰 디스크는 %1GB입니다.</translation>
        </message>
        <message>
            <source>Windows' own drive encryption. Suspend it in Windows so its drive can be made smaller.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows 자체 드라이브 암호화입니다. 드라이브 크기를 줄일 수 있도록 Windows에서 일시 중단하세요.</translation>
        </message>
        <message>
            <source>It keeps Windows half asleep, which can damage files opened from another system.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Windows를 반쯤 절전된 상태로 두는 기능으로, 다른 시스템에서 연 파일이 손상될 수 있습니다.</translation>
        </message>
        <message>
            <source>Wild OS works with it, so leave it on.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>Wild OS는 이 기능과 함께 작동하므로 켜 두세요.</translation>
        </message>
        <message>
            <source>Keep it plugged in until the install finishes.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>설치가 끝날 때까지 전원에 연결해 두세요.</translation>
        </message>
        <message>
            <source>Its drive is still marked as in use, so it can't be made smaller yet. Shut Windows down properly first.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>드라이브가 아직 사용 중으로 표시되어 있어 크기를 줄일 수 없습니다. 먼저 Windows를 제대로 종료하세요.</translation>
        </message>
        <message>
            <source>This PC starts in legacy BIOS mode</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>이 PC는 레거시 BIOS 모드로 시작됩니다</translation>
        </message>
        <message>
            <source>This USB stick is damaged</source>
            <extracomment>A result on the "This PC" page, as a short title.</extracomment>
            <translation>이 USB 스틱은 손상되었습니다</translation>
        </message>
        <message>
            <source>Some of the files on it can't be read, so the install would fail. Download Wild OS again and make a new stick.</source>
            <extracomment>A result on the "This PC" page, explained.</extracomment>
            <translation>일부 파일을 읽을 수 없어 설치가 실패하게 됩니다. Wild OS를 다시 다운로드하고 스틱을 새로 만드세요.</translation>
        </message>
    </context>
    <context>
        <name>encryption</name>
        <message>
            <source>Protect your files</source>
            <translation>파일 보호</translation>
        </message>
        <message>
            <source>Disk password</source>
            <translation>디스크 암호</translation>
        </message>
        <message>
            <source>Too short</source>
            <translation>너무 짧음</translation>
        </message>
        <message>
            <source>Weak</source>
            <comment>password</comment>
            <extracomment>How strong the disk password is.</extracomment>
            <translation>약함</translation>
        </message>
        <message>
            <source>Fair</source>
            <comment>password</comment>
            <translation>보통</translation>
        </message>
        <message>
            <source>Good</source>
            <comment>password</comment>
            <translation>좋음</translation>
        </message>
        <message>
            <source>Strong</source>
            <comment>password</comment>
            <translation>강함</translation>
        </message>
        <message>
            <source>Type it again</source>
            <translation>다시 입력</translation>
        </message>
        <message>
            <source>Passwords match</source>
            <translation>암호가 일치합니다</translation>
        </message>
        <message>
            <source>Passwords do not match yet</source>
            <translation>암호가 아직 일치하지 않습니다</translation>
        </message>
        <message>
            <source>Create a recovery key</source>
            <translation>복구 키 만들기</translation>
        </message>
        <message>
            <source>Wild OS locks its part of the disk with a password you type each time the PC starts.</source>
            <translation>Wild OS는 PC를 시작할 때마다 입력하는 암호로 디스크에서 자신이 사용하는 부분을 잠급니다.</translation>
        </message>
        <message>
            <source>Encrypt this disk</source>
            <translation>이 디스크 암호화</translation>
        </message>
        <message>
            <source>Recommended. Without the password, nobody can read what is on it.</source>
            <translation>권장. 암호가 없으면 아무도 디스크의 내용을 읽을 수 없습니다.</translation>
        </message>
        <message>
            <source>Anyone who has this PC, or takes its disk out, can read your files.</source>
            <translation>이 PC를 손에 넣거나 디스크를 꺼내 간 사람은 누구나 내 파일을 읽을 수 있습니다.</translation>
        </message>
        <message>
            <source>Use at least 8 characters.</source>
            <translation>8자 이상 사용하세요.</translation>
        </message>
        <message>
            <source>A spare way in if you forget the password. You save it or write it down at the end.</source>
            <translation>암호를 잊었을 때를 위한 예비 수단입니다. 마지막에 저장하거나 적어 둡니다.</translation>
        </message>
        <message>
            <source>If you lose both the password and the recovery key, nobody can get your files back, not even us.</source>
            <translation>암호와 복구 키를 모두 잃어버리면 아무도 파일을 되찾을 수 없습니다. 저희도 할 수 없습니다.</translation>
        </message>
        <message>
            <source>If you lose the password, nobody can get your files back, not even us.</source>
            <translation>암호를 잃어버리면 아무도 파일을 되찾을 수 없습니다. 저희도 할 수 없습니다.</translation>
        </message>
        <message>
            <source>You can't turn encryption on later without installing again.</source>
            <translation>나중에 암호화를 켜려면 다시 설치해야 합니다.</translation>
        </message>
    </context>
    <context>
        <name>finishedq</name>
        <message>
            <source>Wild OS is installed</source>
            <translation>Wild OS가 설치되었습니다</translation>
        </message>
        <message>
            <source>Your recovery key</source>
            <translation>내 복구 키</translation>
        </message>
        <message>
            <source>Save to a USB stick</source>
            <translation>USB 메모리에 저장</translation>
        </message>
        <message>
            <source>I've written it down</source>
            <translation>적어 두었습니다</translation>
        </message>
        <message>
            <source>Look again</source>
            <translation>다시 찾기</translation>
        </message>
        <message>
            <source>The recovery key could not be added, so only your disk password unlocks the disk.</source>
            <translation>복구 키를 추가할 수 없어 디스크 암호로만 디스크 잠금을 해제할 수 있습니다.</translation>
        </message>
        <message>
            <source>The install did not finish</source>
            <translation>설치가 완료되지 않았습니다</translation>
        </message>
        <message>
            <source>One thing before you restart. Keep this key somewhere other than this PC.</source>
            <translation>다시 시작하기 전에 한 가지만 확인하세요. 이 키를 이 PC가 아닌 다른 곳에 보관하세요.</translation>
        </message>
        <message>
            <source>Restart now. Next you create your account and join Wi-Fi.</source>
            <translation>지금 다시 시작하세요. 다음으로 계정을 만들고 Wi-Fi에 연결합니다.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account, join Wi-Fi and bring your files across.</source>
            <translation>USB 메모리를 뺀 다음 다시 시작하세요. 다음으로 계정을 만들고 Wi-Fi에 연결하고 파일을 가져옵니다.</translation>
        </message>
        <message>
            <source>Take the USB stick out, then restart. Next you create your account and join Wi-Fi.</source>
            <translation>USB 메모리를 뺀 다음 다시 시작하세요. 다음으로 계정을 만들고 Wi-Fi에 연결합니다.</translation>
        </message>
        <message>
            <source>It unlocks the disk if you forget your password. This is the only time it is shown.</source>
            <translation>암호를 잊었을 때 이 키로 디스크 잠금을 해제합니다. 키는 지금 한 번만 표시됩니다.</translation>
        </message>
        <message>
            <source>%1, plugged in</source>
            <extracomment>Beside the name of a USB stick. %1 is its size.</extracomment>
            <translation>%1, 연결됨</translation>
        </message>
        <message>
            <source>Save here</source>
            <translation>여기에 저장</translation>
        </message>
        <message>
            <source>No USB stick found</source>
            <translation>USB 메모리를 찾을 수 없음</translation>
        </message>
        <message>
            <source>Plug one in, other than the one Wild OS is on, then press Look again.</source>
            <translation>Wild OS가 들어 있는 것 말고 다른 USB 메모리를 연결한 다음 "다시 찾기"를 누르세요.</translation>
        </message>
        <message>
            <source>You wrote down your recovery key.</source>
            <translation>복구 키를 적어 두었습니다.</translation>
        </message>
        <message>
            <source>Your recovery key was saved to the USB stick.</source>
            <translation>복구 키를 USB 메모리에 저장했습니다.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or Windows.</source>
            <translation>PC가 시작되면 메뉴에서 Wild OS 또는 Windows를 선택할 수 있습니다.</translation>
        </message>
        <message>
            <source>When the PC starts, a menu lets you choose Wild OS or your other system.</source>
            <translation>PC가 시작되면 메뉴에서 Wild OS 또는 다른 시스템을 선택할 수 있습니다.</translation>
        </message>
        <message>
            <source>It stopped while preparing the disk. Nothing was added to the start-up menu.</source>
            <translation>디스크를 준비하는 중에 중지되었습니다. 부팅 메뉴에는 아무것도 추가되지 않았습니다.</translation>
        </message>
        <message>
            <source>It stopped while locking the disk with your password. Nothing was added to the start-up menu.</source>
            <translation>암호로 디스크를 잠그는 중에 중지되었습니다. 부팅 메뉴에는 아무것도 추가되지 않았습니다.</translation>
        </message>
        <message>
            <source>It stopped while copying system files. Nothing was added to the start-up menu.</source>
            <translation>시스템 파일을 복사하는 중에 중지되었습니다. 부팅 메뉴에는 아무것도 추가되지 않았습니다.</translation>
        </message>
        <message>
            <source>It stopped while applying your choices. Nothing was added to the start-up menu.</source>
            <translation>선택한 내용을 적용하는 중에 중지되었습니다. 부팅 메뉴에는 아무것도 추가되지 않았습니다.</translation>
        </message>
        <message>
            <source>It stopped while setting up the start-up menu.</source>
            <translation>부팅 메뉴를 설정하는 중에 중지되었습니다.</translation>
        </message>
        <message>
            <source>What went wrong</source>
            <translation>발생한 문제</translation>
        </message>
        <message>
            <source>What to try</source>
            <translation>해결 방법</translation>
        </message>
        <message>
            <source>Use a different USB port, or make the stick again on another computer, then start over.</source>
            <translation>다른 USB 포트를 사용하거나 다른 컴퓨터에서 USB 메모리를 다시 만든 다음 처음부터 다시 시작하세요.</translation>
        </message>
        <message>
            <source>Start over. If it stops in the same place, ask for help at wildos.io and send the log.</source>
            <translation>처음부터 다시 시작하세요. 같은 곳에서 멈추면 wildos.io에서 도움을 요청하고 로그를 보내 주세요.</translation>
        </message>
        <message>
            <source>Full details</source>
            <translation>전체 세부 정보</translation>
        </message>
        <message>
            <source>Saved as installation.log in the Home folder of this session.</source>
            <translation>이 세션의 홈 폴더에 installation.log로 저장되었습니다.</translation>
        </message>
        <message>
            <source>The log says what the installer did, step by step.</source>
            <translation>로그에는 설치 관리자가 한 작업이 단계별로 기록되어 있습니다.</translation>
        </message>
        <message>
            <source>Open the log</source>
            <translation>로그 열기</translation>
        </message>
    </context>
    <context>
        <name>install-job</name>
        <message>
            <source>The licence was not accepted</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>라이선스에 동의하지 않았습니다</translation>
        </message>
        <message>
            <source>Wild OS installs only after the box on the first page is ticked. Nothing on this computer has been changed.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>Wild OS는 첫 페이지의 확인란을 선택한 후에만 설치됩니다. 이 컴퓨터에서 아무것도 변경되지 않았습니다.</translation>
        </message>
        <message>
            <source>The recovery key could not be added</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>복구 키를 추가할 수 없습니다</translation>
        </message>
        <message>
            <source>The installer lost the disk password or the recovery key before it could add the key.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>키를 추가하기 전에 설치 관리자에서 디스크 암호 또는 복구 키가 손실되었습니다.</translation>
        </message>
        <message>
            <source>The installer found no encrypted partition to add it to.</source>
            <extracomment>Shown on the page of a failed install.</extracomment>
            <translation>설치 관리자가 키를 추가할 암호화된 파티션을 찾지 못했습니다.</translation>
        </message>
        <message>
            <source>cryptsetup could not add it to {}: {}</source>
            <extracomment>Shown on the page of a failed install. The first {} is a disk partition such as /dev/sda2, the second the program's own error. Keep both, in this order.</extracomment>
            <translation>cryptsetup이 {}에 키를 추가할 수 없습니다: {}</translation>
        </message>
    </context>
    <context>
        <name>install-wildos.desktop</name>
        <message>
            <source>Install Wild OS</source>
            <extracomment>The icon on the live desktop and in Start.</extracomment>
            <translation>Wild OS 설치</translation>
        </message>
        <message>
            <source>System Installer</source>
            <extracomment>What kind of app it is.</extracomment>
            <translation>시스템 설치 관리자</translation>
        </message>
        <message>
            <source>Install Wild OS to this computer</source>
            <extracomment>The tooltip.</extracomment>
            <translation>이 컴퓨터에 Wild OS를 설치합니다</translation>
        </message>
        <message>
            <source>install;installer;calamares;setup;</source>
            <extracomment>Words that find it in search. Keep the semicolons, one after each word.</extracomment>
            <translation>설치;설치 관리자;calamares;설정;</translation>
        </message>
    </context>
    <context>
        <name>keyboardq</name>
        <message>
            <source>Search layouts</source>
            <translation>레이아웃 검색</translation>
        </message>
        <message>
            <source>No layout matches "%1"</source>
            <translation>"%1"과(와) 일치하는 레이아웃이 없습니다</translation>
        </message>
        <message>
            <source>Choose your language and keyboard</source>
            <translation>언어와 키보드를 선택하세요</translation>
        </message>
        <message>
            <source>Wild OS uses these from now on, and after it is installed.</source>
            <translation>Wild OS는 지금부터, 그리고 설치 후에도 이 설정을 사용합니다.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>언어</translation>
        </message>
        <message>
            <source>Search languages</source>
            <translation>언어 검색</translation>
        </message>
        <message>
            <source>No language matches "%1"</source>
            <translation>"%1"과(와) 일치하는 언어가 없습니다</translation>
        </message>
        <message>
            <source>Keyboard</source>
            <translation>키보드</translation>
        </message>
        <message>
            <source>Try your keys</source>
            <translation>키 테스트</translation>
        </message>
        <message>
            <source>Type a few letters and symbols, for example %1</source>
            <extracomment>%1 is a few characters whose keys differ between layouts.</extracomment>
            <translation>글자와 기호를 몇 개 입력하세요. 예: %1</translation>
        </message>
        <message>
            <source>Your disk password is typed with this keyboard, so check the symbols you use in it.</source>
            <translation>디스크 암호는 이 키보드로 입력하므로 암호에 쓸 기호를 확인하세요.</translation>
        </message>
    </context>
    <context>
        <name>licence</name>
        <message>
            <source>Free software, with no warranty</source>
            <translation>보증이 없는 자유 소프트웨어</translation>
        </message>
        <message>
            <source>Yours to use, copy, change and share</source>
            <translation>자유롭게 사용, 복사, 변경, 공유할 수 있습니다</translation>
        </message>
        <message>
            <source>It comes as it is, with no warranty</source>
            <translation>있는 그대로, 보증 없이 제공됩니다</translation>
        </message>
        <message>
            <source>Nobody promises that Wild OS will work on this PC, suit a particular job or be free of faults.</source>
            <translation>Wild OS가 이 PC에서 작동하거나 특정 용도에 적합하거나 결함이 없다고 아무도 보장하지 않습니다.</translation>
        </message>
        <message>
            <source>The people who make it are not liable</source>
            <translation>만든 사람은 책임을 지지 않습니다</translation>
        </message>
        <message>
            <source>Back up before you carry on</source>
            <translation>계속하기 전에 백업하세요</translation>
        </message>
        <message>
            <source>Installing changes your disk. Copy anything you cannot afford to lose somewhere safe first.</source>
            <translation>설치하면 디스크가 변경됩니다. 잃어서는 안 되는 내용은 먼저 안전한 곳에 복사하세요.</translation>
        </message>
        <message>
            <source>Read the full licence</source>
            <translation>라이선스 전문 읽기</translation>
        </message>
        <message>
            <source>Wild OS is free and open source. Here is what that means before you install it.</source>
            <translation>Wild OS는 무료 오픈 소스입니다. 설치하기 전에 그 의미를 확인하세요.</translation>
        </message>
        <message>
            <source>Released under the GNU General Public License, version 3 or later. No fee and no account.</source>
            <translation>GNU General Public License 버전 3 이상으로 배포됩니다. 요금도 계정도 필요 없습니다.</translation>
        </message>
        <message>
            <source>If files or work are lost or a PC will not start, the project and its contributors are not responsible, as far as the law allows.</source>
            <translation>파일이나 작업 내용이 손실되거나 PC가 시작되지 않더라도 법이 허용하는 범위에서 프로젝트와 기여자는 책임을 지지 않습니다.</translation>
        </message>
        <message>
            <source>I accept that Wild OS comes with no warranty and that I install it at my own risk.</source>
            <translation>Wild OS는 보증 없이 제공되며, 설치에 따른 위험은 본인이 부담한다는 데 동의합니다.</translation>
        </message>
        <message>
            <source>Other software keeps its own terms: Brave, hardware drivers and anything you add from the Store. Windows programs need your own Windows licence and Microsoft's terms.</source>
            <translation>다른 소프트웨어에는 각각의 약관이 적용됩니다. Brave, 하드웨어 드라이버, Store에서 추가한 항목이 여기에 해당합니다. Windows 프로그램에는 본인의 Windows 라이선스와 Microsoft 약관 동의가 필요합니다.</translation>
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
            <translation>메일 및 일정</translation>
        </message>
        <message>
            <source>Notes</source>
            <translation>메모</translation>
        </message>
        <message>
            <source>Your setup</source>
            <translation>내 설정</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 프로그램</translation>
        </message>
        <message>
            <source>Games</source>
            <translation>게임</translation>
        </message>
        <message>
            <source>Apps</source>
            <translation>앱</translation>
        </message>
        <message>
            <source>A real copy of Windows runs out of sight. Its programs appear in Start like any other app.</source>
            <translation>실제 Windows가 보이지 않는 곳에서 실행됩니다. Windows 프로그램은 다른 앱처럼 시작 메뉴에 나타납니다.</translation>
        </message>
        <message>
            <source>Pick where your games come from. Wild OS installs those and turns on what they need.</source>
            <translation>게임을 어디에서 받는지 선택하세요. Wild OS가 해당 앱을 설치하고 필요한 기능을 켭니다.</translation>
        </message>
        <message>
            <source>Do you want to run Windows programs?</source>
            <translation>Windows 프로그램을 실행하시겠습니까?</translation>
        </message>
        <message>
            <source>This PC has %1 GB of memory and this needs 8 GB, so it can't be turned on here.</source>
            <translation>이 PC의 메모리는 %1GB인데 이 기능에는 8GB가 필요하므로 여기서는 켤 수 없습니다.</translation>
        </message>
        <message>
            <source>Do you want to play games?</source>
            <translation>게임을 하시겠습니까?</translation>
        </message>
        <message>
            <source>Sets this PC up for Steam. Most Windows games run here without Windows.</source>
            <translation>이 PC에서 Steam을 쓸 수 있게 설정합니다. 대부분의 Windows 게임은 Windows 없이도 여기서 실행됩니다.</translation>
        </message>
        <message>
            <source>Let me choose</source>
            <translation>직접 선택</translation>
        </message>
        <message>
            <source>Which browser do you want?</source>
            <translation>어떤 브라우저를 사용하시겠습니까?</translation>
        </message>
        <message>
            <source>How should Wild OS run?</source>
            <translation>Wild OS를 어떻게 실행할까요?</translation>
        </message>
        <message>
            <source>Full experience</source>
            <translation>전체 기능</translation>
        </message>
        <message>
            <source>Glass, animations and widgets, tuned for speed. Best with 8 GB of memory or more.</source>
            <translation>유리 효과, 애니메이션, 위젯을 빠르게 작동하도록 조정했습니다. 메모리가 8GB 이상인 PC에 적합합니다.</translation>
        </message>
        <message>
            <source>Light on memory</source>
            <translation>메모리 절약</translation>
        </message>
        <message>
            <source>Less running in the background, and memory compressed when idle. Best on older PCs.</source>
            <translation>백그라운드 작업을 줄이고 쓰지 않는 메모리를 압축합니다. 오래된 PC에 적합합니다.</translation>
        </message>
        <message>
            <source>Can this PC do it?</source>
            <translation>이 PC에서 가능한가요?</translation>
        </message>
        <message>
            <source>Memory</source>
            <translation>메모리</translation>
        </message>
        <message>
            <source>%1 GB in this PC. It needs 8 GB.</source>
            <translation>이 PC의 메모리는 %1GB입니다. 8GB가 필요합니다.</translation>
        </message>
        <message>
            <source>Virtualisation</source>
            <translation>가상화</translation>
        </message>
        <message>
            <source>Switched on.</source>
            <translation>켜져 있습니다.</translation>
        </message>
        <message>
            <source>Switched off in this PC's firmware. It has to be on first, and takes a minute.</source>
            <translation>이 PC의 펌웨어에서 꺼져 있습니다. 먼저 켜야 하며 1분이면 됩니다.</translation>
        </message>
        <message>
            <source>Windows licence</source>
            <translation>Windows 라이선스</translation>
        </message>
        <message>
            <source>This PC came with Windows 11 Pro, so its own licence is used. Nothing to buy.</source>
            <translation>이 PC는 Windows 11 Pro와 함께 제공되었으므로 해당 라이선스를 사용합니다. 따로 구입할 것이 없습니다.</translation>
        </message>
        <message>
            <source>This PC came with Windows Home. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>이 PC는 Windows Home과 함께 제공되었습니다. 설정 중에 Windows 11 Pro 키를 입력하라는 메시지가 표시됩니다.</translation>
        </message>
        <message>
            <source>This PC came with a Windows licence, so it is used. If it is for Windows Home, you will be asked for a Windows 11 Pro key during setup.</source>
            <translation>이 PC는 Windows 라이선스와 함께 제공되었으므로 그 라이선스를 사용합니다. Windows Home용이면 설정 중에 Windows 11 Pro 키를 입력하라는 메시지가 표시됩니다.</translation>
        </message>
        <message>
            <source>Your choices</source>
            <translation>선택 사항</translation>
        </message>
        <message>
            <source>Memory Windows may use</source>
            <translation>Windows가 사용할 수 있는 메모리</translation>
        </message>
        <message>
            <source>Only while a Windows program is open</source>
            <translation>Windows 프로그램이 열려 있는 동안에만 사용</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>When to set it up</source>
            <translation>설정할 시기</translation>
        </message>
        <message>
            <source>About 35 minutes in the background. You can use the PC meanwhile</source>
            <translation>백그라운드에서 약 35분이 걸립니다. 그동안 PC를 사용할 수 있습니다</translation>
        </message>
        <message>
            <source>Straight after install</source>
            <translation>설치 후 바로</translation>
        </message>
        <message>
            <source>I'll start it later</source>
            <translation>나중에 직접 시작</translation>
        </message>
        <message>
            <source>I accept Microsoft's licence terms for %1</source>
            <translation>%1에 대한 Microsoft 라이선스 약관에 동의합니다</translation>
        </message>
        <message>
            <source>The biggest store. Most Windows games on it run here as they are.</source>
            <translation>가장 큰 스토어입니다. 이곳의 Windows 게임은 대부분 그대로 실행됩니다.</translation>
        </message>
        <message>
            <source>Epic Games and GOG</source>
            <translation>Epic Games 및 GOG</translation>
        </message>
        <message>
            <source>Both in one place, through the Heroic app.</source>
            <translation>Heroic 앱으로 둘 다 한곳에서 이용합니다.</translation>
        </message>
        <message>
            <source>Started the modern way</source>
            <translation>최신 방식으로 시작됨</translation>
        </message>
        <message>
            <source>Started the old way</source>
            <translation>예전 방식으로 시작됨</translation>
        </message>
        <message>
            <source>This installer was started in UEFI mode.</source>
            <translation>이 설치 관리자는 UEFI 모드로 시작되었습니다.</translation>
        </message>
        <message>
            <source>Secure Boot</source>
            <translation>보안 부팅</translation>
        </message>
        <message>
            <source>Switched off. Wild OS walks you through turning it on after the install.</source>
            <translation>꺼져 있습니다. 설치 후 Wild OS가 켜는 방법을 단계별로 안내합니다.</translation>
        </message>
        <message>
            <source>Security chip</source>
            <translation>보안 칩</translation>
        </message>
        <message>
            <source>This PC has a TPM 2.0 chip.</source>
            <translation>이 PC에는 TPM 2.0 칩이 있습니다.</translation>
        </message>
        <message>
            <source>These games need a TPM 2.0 chip and this PC doesn't have one.</source>
            <translation>이런 게임에는 TPM 2.0 칩이 필요하지만 이 PC에는 없습니다.</translation>
        </message>
        <message>
            <source>No</source>
            <translation>아니요</translation>
        </message>
        <message>
            <source>Yes</source>
            <translation>예</translation>
        </message>
        <message>
            <source>Documents</source>
            <translation>문서</translation>
        </message>
        <message>
            <source>Spreadsheets</source>
            <translation>스프레드시트</translation>
        </message>
        <message>
            <source>Presentations</source>
            <translation>프레젠테이션</translation>
        </message>
        <message>
            <source>Email, events, people and tasks</source>
            <translation>메일, 일정, 연락처, 할 일</translation>
        </message>
        <message>
            <source>Quick notes and lists</source>
            <translation>빠른 메모와 목록</translation>
        </message>
        <message>
            <source>Five questions. Any answer can be changed later in Settings.</source>
            <translation>질문은 다섯 개입니다. 모든 답은 나중에 설정에서 바꿀 수 있습니다.</translation>
        </message>
        <message>
            <source>Turn off anything you don't want. It all stays in the Store.</source>
            <translation>원하지 않는 항목은 끄세요. 모두 Store에 그대로 있습니다.</translation>
        </message>
        <message>
            <source>Such as Microsoft Office, using a real copy of Windows in the background. Takes 45 GB of disk and a Windows 11 Pro licence.</source>
            <translation>Microsoft Office 같은 프로그램을 백그라운드에서 실행되는 실제 Windows로 사용합니다. 디스크 공간 45GB와 Windows 11 Pro 라이선스가 필요합니다.</translation>
        </message>
        <message>
            <source>Do you want the Wild OS office apps?</source>
            <translation>Wild OS 오피스 앱을 설치하시겠습니까?</translation>
        </message>
        <message>
            <source>Write, Tables, Slides, Mail and Calendar, and Notes. Music, Videos, PDF and Capture come either way.</source>
            <translation>Write, Tables, Slides, 메일 및 일정, 메모입니다. 음악, 비디오, PDF, Capture는 어느 쪽이든 포함됩니다.</translation>
        </message>
        <message>
            <source>All</source>
            <extracomment>The choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>모두</translation>
        </message>
        <message>
            <source>None</source>
            <extracomment>One of the choices beside "Do you want the Wild OS office apps?"</extracomment>
            <translation>없음</translation>
        </message>
        <message>
            <source>Brave is built in and blocks adverts and trackers.</source>
            <translation>Brave는 기본으로 포함되어 있으며 광고와 추적기를 차단합니다.</translation>
        </message>
        <message>
            <source>%1 is installed when you first sign in and becomes your default.</source>
            <translation>%1은(는) 처음 로그인할 때 설치되고 기본 브라우저가 됩니다.</translation>
        </message>
        <message>
            <source>None found on this PC. You will be asked for a Windows 11 Pro key during setup.</source>
            <translation>이 PC에서 찾을 수 없습니다. 설정 중에 Windows 11 Pro 키를 입력하라는 메시지가 표시됩니다.</translation>
        </message>
        <message>
            <source>Read Microsoft's terms</source>
            <translation>Microsoft 약관 읽기</translation>
        </message>
        <message>
            <source>Online games with anti-cheat</source>
            <translation>안티치트를 사용하는 온라인 게임</translation>
        </message>
        <message>
            <source>Some only start on a PC that can prove it hasn't been tampered with. This gets it ready for them.</source>
            <translation>일부 게임은 변조되지 않았음을 증명할 수 있는 PC에서만 시작됩니다. 이 옵션은 그런 게임을 위해 PC를 준비합니다.</translation>
        </message>
        <message>
            <source>Can this PC do anti-cheat?</source>
            <translation>이 PC에서 안티치트를 사용할 수 있나요?</translation>
        </message>
        <message>
            <source>Anti-cheat can never work in legacy mode. Restart the installer in UEFI mode first.</source>
            <translation>레거시 모드에서는 안티치트가 절대 작동하지 않습니다. 먼저 설치 관리자를 UEFI 모드로 다시 시작하세요.</translation>
        </message>
        <message>
            <source>32-bit support, which Steam and many games need, is turned on for you.</source>
            <translation>Steam과 많은 게임에 필요한 32비트 지원은 자동으로 켜집니다.</translation>
        </message>
    </context>
    <context>
        <name>show</name>
        <message>
            <source>Prepare disk</source>
            <translation>디스크 준비</translation>
        </message>
        <message>
            <source>Preparing the disk</source>
            <translation>디스크를 준비하는 중</translation>
        </message>
        <message>
            <source>Encryption</source>
            <translation>암호화</translation>
        </message>
        <message>
            <source>Locking the disk with your password</source>
            <translation>암호로 디스크를 잠그는 중</translation>
        </message>
        <message>
            <source>System files</source>
            <translation>시스템 파일</translation>
        </message>
        <message>
            <source>Copying system files</source>
            <translation>시스템 파일을 복사하는 중</translation>
        </message>
        <message>
            <source>Settings</source>
            <extracomment>A step of the install, not the Settings app: the language, keyboard and the answers given.</extracomment>
            <translation>설정</translation>
        </message>
        <message>
            <source>Start-up menu</source>
            <translation>부팅 메뉴</translation>
        </message>
        <message>
            <source>Setting up the start-up menu</source>
            <translation>부팅 메뉴를 설정하는 중</translation>
        </message>
        <message>
            <source>Still working on this step. Some computers take a few minutes here.</source>
            <translation>아직 이 단계를 진행 중입니다. 일부 컴퓨터에서는 여기에서 몇 분이 걸립니다.</translation>
        </message>
        <message numerus="yes">
            <source>Still working on this step, %n minute(s) so far. Some computers take a few minutes here.</source>
            <translation>
                <numerusform>아직 이 단계를 진행 중입니다(지금까지 %n분). 일부 컴퓨터에서는 여기에서 몇 분이 걸립니다.</numerusform>
            </translation>
        </message>
        <message>
            <source>Installing Wild OS</source>
            <translation>Wild OS 설치 중</translation>
        </message>
        <message>
            <source>This takes about 10 minutes. You can leave it running and come back.</source>
            <translation>약 10분이 걸립니다. 그대로 두고 나중에 돌아와도 됩니다.</translation>
        </message>
        <message>
            <source>Finishing</source>
            <translation>마무리</translation>
        </message>
        <message>
            <source>Working out the time left</source>
            <translation>남은 시간 계산 중</translation>
        </message>
        <message>
            <source>About a minute left</source>
            <translation>약 1분 남음</translation>
        </message>
        <message numerus="yes">
            <source>About %n minute(s) left</source>
            <translation>
                <numerusform>약 %n분 남음</numerusform>
            </translation>
        </message>
        <message>
            <source>Installation progress</source>
            <translation>설치 진행률</translation>
        </message>
        <message>
            <source>Off</source>
            <extracomment>Under the "Encryption" step of the install: it was skipped.</extracomment>
            <translation>끔</translation>
        </message>
        <message>
            <source>Done</source>
            <extracomment>Under a step of the install that is finished.</extracomment>
            <translation>완료</translation>
        </message>
        <message>
            <source>Now</source>
            <extracomment>Under the step the install is at.</extracomment>
            <translation>진행 중</translation>
        </message>
        <message>
            <source>Last</source>
            <extracomment>Under the last step of the install, still to come.</extracomment>
            <translation>마지막</translation>
        </message>
        <message>
            <source>Next</source>
            <extracomment>Under the step that comes after the one the install is at.</extracomment>
            <translation>다음</translation>
        </message>
        <message>
            <source>Applying your language, keyboard and choices</source>
            <translation>언어, 키보드, 선택한 내용을 적용하는 중</translation>
        </message>
        <message>
            <source>Everything starts here</source>
            <translation>모든 것은 여기서 시작됩니다</translation>
        </message>
        <message>
            <source>Press the Windows key and type. Start finds apps, files and settings on this PC, and nothing you type leaves it.</source>
            <translation>Windows 키를 누르고 입력하세요. 시작에서 이 PC의 앱, 파일, 설정을 찾아 주며, 입력한 내용은 PC 밖으로 나가지 않습니다.</translation>
        </message>
        <message>
            <source>Mail and calendar, built in</source>
            <translation>기본 제공되는 메일과 일정</translation>
        </message>
        <message>
            <source>Add your email accounts once and your messages, events and people are together.</source>
            <translation>메일 계정을 한 번만 추가하면 메시지, 일정, 연락처가 한곳에 모입니다.</translation>
        </message>
        <message>
            <source>Open the files you have</source>
            <translation>가지고 있는 파일 열기</translation>
        </message>
        <message>
            <source>Tables, Write and Slides open and save Excel, Word and PowerPoint files.</source>
            <translation>Tables, Write, Slides에서 Excel, Word, PowerPoint 파일을 열고 저장할 수 있습니다.</translation>
        </message>
    </context>
    <context>
        <name>summaryq</name>
        <message>
            <source>%1, %2</source>
            <extracomment>The name of a disk and its size.</extracomment>
            <translation>%1(%2)</translation>
        </message>
        <message>
            <source>Ready to install</source>
            <translation>설치할 준비 완료</translation>
        </message>
        <message>
            <source>%1 GB</source>
            <extracomment>A size. GB as people write it: Go in French, for instance.</extracomment>
            <translation>%1GB</translation>
        </message>
        <message>
            <source>%1, not encrypted</source>
            <translation>%1, 암호화되지 않음</translation>
        </message>
        <message>
            <source>Where</source>
            <extracomment>The row that says which disk Wild OS goes on.</extracomment>
            <translation>위치</translation>
        </message>
        <message>
            <source>Other system</source>
            <translation>다른 시스템</translation>
        </message>
        <message>
            <source>Will erase</source>
            <extracomment>A row of the summary. Its answer is "Nothing", or the names of partitions.</extracomment>
            <translation>지울 항목</translation>
        </message>
        <message>
            <source>Nothing</source>
            <translation>없음</translation>
        </message>
        <message>
            <source>Everything on this disk</source>
            <translation>이 디스크의 모든 내용</translation>
        </message>
        <message>
            <source>Change</source>
            <extracomment>A link beside a row of the summary, back to where it was chosen.</extracomment>
            <translation>변경</translation>
        </message>
        <message>
            <source>Anti-cheat</source>
            <translation>안티치트</translation>
        </message>
        <message>
            <source>Windows programs</source>
            <translation>Windows 프로그램</translation>
        </message>
        <message>
            <source>%1 and %2 of the 5 office apps</source>
            <translation>%1 및 오피스 앱 5개 중 %2개</translation>
        </message>
        <message>
            <source>Comes with</source>
            <translation>포함된 앱</translation>
        </message>
        <message>
            <source>After you sign in</source>
            <translation>로그인한 후</translation>
        </message>
        <message>
            <source>%1, set up in the background</source>
            <translation>%1, 백그라운드에서 설정</translation>
        </message>
        <message>
            <source>Nothing more to set up</source>
            <translation>더 설정할 것이 없습니다</translation>
        </message>
        <message>
            <source>This is the last step before anything on your disk changes.</source>
            <translation>디스크가 변경되기 전 마지막 단계입니다.</translation>
        </message>
        <message>
            <source>%1, without the office apps</source>
            <translation>%1, 오피스 앱 제외</translation>
        </message>
        <message>
            <source>%1 and all the office apps</source>
            <translation>%1 및 모든 오피스 앱</translation>
        </message>
        <message>
            <source>%1, light on memory</source>
            <extracomment>%1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.</extracomment>
            <translation>%1, 메모리 절약</translation>
        </message>
        <message>
            <source>%1, full experience</source>
            <translation>%1, 전체 기능</translation>
        </message>
        <message>
            <source>Beside Windows, which shrinks to %1</source>
            <translation>Windows와 나란히 설치, Windows는 %1(으)로 축소</translation>
        </message>
        <message>
            <source>Beside the other system, which shrinks to %1</source>
            <translation>다른 시스템과 나란히 설치, 그 시스템은 %1(으)로 축소</translation>
        </message>
        <message>
            <source>In place of %1</source>
            <extracomment>%1 is the name of a partition, such as "Data".</extracomment>
            <translation>%1 대체</translation>
        </message>
        <message>
            <source>In place of Windows</source>
            <translation>Windows 대체</translation>
        </message>
        <message>
            <source>The whole disk</source>
            <translation>전체 디스크</translation>
        </message>
        <message>
            <source>The partitions you set up</source>
            <translation>직접 설정한 파티션</translation>
        </message>
        <message>
            <source>%1, encrypted</source>
            <extracomment>%1 is where Wild OS goes, such as "In place of Windows".</extracomment>
            <translation>%1, 암호화됨</translation>
        </message>
        <message>
            <source>Including Windows and all its files and programs.</source>
            <translation>Windows와 그 안의 모든 파일 및 프로그램이 포함됩니다.</translation>
        </message>
        <message>
            <source>Including the other system and all its files.</source>
            <translation>다른 시스템과 그 안의 모든 파일이 포함됩니다.</translation>
        </message>
        <message>
            <source>Language</source>
            <translation>언어</translation>
        </message>
        <message>
            <source>%1, %2 keyboard</source>
            <extracomment>The language, then the name of a keyboard layout.</extracomment>
            <translation>%1, %2 키보드</translation>
        </message>
        <message>
            <source>Takes about 10 minutes. Keep the PC plugged in.</source>
            <translation>약 10분 걸립니다. PC를 전원에 연결해 두세요.</translation>
        </message>
    </context>
    <context>
        <name>welcomeq</name>
        <message>
            <source>Checking this computer.</source>
            <translation>이 컴퓨터를 확인하는 중입니다.</translation>
        </message>
        <message>
            <source>Wild OS cannot be installed on this computer</source>
            <translation>이 컴퓨터에는 Wild OS를 설치할 수 없습니다</translation>
        </message>
        <message>
            <source>This PC</source>
            <translation>이 PC</translation>
        </message>
        <message>
            <source>One thing in Windows needs changing before Wild OS can sit beside it. Replacing Windows needs no change.</source>
            <translation>Wild OS를 Windows와 나란히 설치하려면 먼저 Windows에서 한 가지를 바꿔야 합니다. Windows를 대체하는 경우에는 바꿀 필요가 없습니다.</translation>
        </message>
        <message>
            <source>Two things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs neither.</source>
            <translation>Wild OS를 Windows와 나란히 설치하려면 먼저 Windows에서 두 가지를 바꿔야 합니다. Windows를 대체하는 경우에는 둘 다 바꿀 필요가 없습니다.</translation>
        </message>
        <message>
            <source>Three things in Windows need changing before Wild OS can sit beside it. Replacing Windows needs none of them.</source>
            <translation>Wild OS를 Windows와 나란히 설치하려면 먼저 Windows에서 세 가지를 바꿔야 합니다. Windows를 대체하는 경우에는 모두 바꿀 필요가 없습니다.</translation>
        </message>
        <message>
            <source>One thing needs your attention.</source>
            <translation>확인이 필요한 항목이 하나 있습니다.</translation>
        </message>
        <message>
            <source>Everything is ready for Wild OS.</source>
            <translation>Wild OS를 설치할 준비가 모두 되었습니다.</translation>
        </message>
    </context>
</TS>
