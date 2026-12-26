import QtQuick
import QtTest
import WildOS.Mail

// People and Tasks fold in a small window as Mail does: the lists open over
// the page, then the list and its details take turns, and the ribbon keeps
// its icons when the names no longer fit.
TestCase {
    name: "smallpages"
    when: windowShown
    width: 1200
    height: 700
    visible: true

    Rectangle {
        id: holder
        width: 1100
        height: 700
        color: "#202124"
        PeoplePage {
            id: people
            anchors.fill: parent
        }
        TasksPage {
            id: tasks
            anchors.fill: parent
            visible: false
        }
    }

    function find(item, wanted) {
        if (wanted(item)) {
            return item;
        }
        for (const child of item.children) {
            const found = find(child, wanted);
            if (found) {
                return found;
            }
        }
        return null;
    }
    function button(page, name) {
        return find(page, i => i.visible && (i.tip === name || i.text === name) && i.clicked !== undefined);
    }
    function picture(name) {
        let done = false;
        holder.grabToImage(r => {
            r.saveToFile("/out/" + name + ".png");
            done = true;
        });
        tryVerify(() => done);
    }
    function check(page, name, person, listRow, sample) {
        people.visible = page === people;
        tasks.visible = page === tasks;
        for (const w of [1100, 800, 620, 450]) {
            holder.width = w;
            page.current = person;
            page.detailOpen = false;
            wait(250);
            picture(name + w);
            const ribbon = find(page, i => i.folded !== undefined);
            const row = find(ribbon, i => i.visible && i.spacing === 2 && i.parent.radius !== undefined && i.children.length > 4);
            for (const item of row.children) {
                verify(!item.visible || item.x + item.width <= row.width + 1, name + " " + w + ": the ribbon runs off its end");
            }
            compare(ribbon.folded, w < 850, name + " " + w);
            const all = button(page, listRow);
            compare(!!all, w >= 850, name + " " + w + ": the lists on the left");
            if (w < 850) {
                button(page, "Show the lists").clicked();
                wait(100);
                picture(name + w + "-lists");
                const row2 = button(page, listRow);
                verify(row2);
                row2.clicked();
                verify(!page.paneOpen);
            }
            compare(page.showsDetail, w >= 680, name + " " + w + ": the details");
            if (w < 680) {
                page.current = person;
                page.detailOpen = true;
                wait(250);
                verify(page.showsDetail);
                picture(name + w + "-details");
                button(page, "Back").clicked();
                verify(!page.showsDetail);
            }
        }
    }

    function test_people() {
        check(people, "people", { key: "a", name: "Alexandra Bell", initials: "AB", colour: 2, emails: [{ type: "WORK", value: "alexandra@good.test" }], phones: [{ type: "CELL", value: "07700 900123" }], groups: ["Friends"], lists: [], bookName: "Personal" }, "All contacts");
    }
    function test_tasks() {
        check(tasks, "tasks", { key: "a", title: "Book the train", rawTitle: "Book the train", notes: "", steps: [], done: false }, "My day");
    }
}
