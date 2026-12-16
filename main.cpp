// 第六章扩展项目：自习室计费单
// 编译标准：C++17
// 示例编译：g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study_room
//
// 本程序保留第四章的 Time、StudySession 和计费规则，并完成：
// 1. 对象数组、姓名、按编号查找、指针结算和批量统计；
// 2. 11 项规定测试；
// 3. 设计关系图见同目录 design.pdf；
// 4. 拓展 B（二维座位数组）见 extension_seats.cpp。

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

enum class SeatType { Standard, Quiet };

namespace {
std::string seatTypeName(SeatType type);
}

class Time {
public:
    Time(int h = 0, int m = 0);
    int toMinutes() const;
    void show() const;

private:
    int hour;
    int minute;
};

class StudySession {
public:
    StudySession(int id,
                 SeatType type,
                 const Time& start,
                 const std::string& nameValue = "");
    StudySession(const StudySession& other) = default;

    int getId() const;
    const std::string& getName() const;
    void setName(const std::string& value);

    bool finish(const Time& end);
    bool isFinished() const;
    int durationMinutes() const;
    int feeYuan() const;
    void show() const;

private:
    int id;
    std::string name;
    SeatType type;
    Time startTime, endTime;
    bool finished;
};

Time::Time(int h, int m) {
    if (h < 0 || h > 23 || m < 0 || m > 59) {
        throw std::invalid_argument("时间必须使用合法的 24 小时制小时和分钟");
    }
    hour = h;
    minute = m;
}

int Time::toMinutes() const {
    return hour * 60 + minute;
}

void Time::show() const {
    std::cout << std::setfill('0') << std::setw(2) << hour << ':'
              << std::setw(2) << minute << std::setfill(' ');
}

StudySession::StudySession(int idValue,
                           SeatType typeValue,
                           const Time& start,
                           const std::string& nameValue)
    : id(idValue),
      name(nameValue),
      type(typeValue),
      startTime(start),
      endTime(),
      finished(false) {}

int StudySession::getId() const {
    return id;
}

const std::string& StudySession::getName() const {
    return name;
}

void StudySession::setName(const std::string& value) {
    // 直接保存整个 std::string，不做去掉首尾空格或按空格拆词的处理。
    name = value;
}

bool StudySession::finish(const Time& end) {
    if (finished || end.toMinutes() <= startTime.toMinutes()) {
        return false;
    }

    endTime = end;
    finished = true;
    return true;
}

bool StudySession::isFinished() const {
    return finished;
}

int StudySession::durationMinutes() const {
    if (!finished) {
        return 0;
    }
    return endTime.toMinutes() - startTime.toMinutes();
}

int StudySession::feeYuan() const {
    if (!finished) {
        return 0;
    }

    const int halfHourSegments = (durationMinutes() + 29) / 30;
    int rate = 0;
    switch (type) {
        case SeatType::Standard:
            rate = 2;
            break;
        case SeatType::Quiet:
            rate = 3;
            break;
    }
    return halfHourSegments * rate;
}

void StudySession::show() const {
    std::cout << "编号 " << id << " | 姓名 " << name << " | "
              << seatTypeName(type) << " | ";
    startTime.show();
    std::cout << " - ";

    if (!finished) {
        std::cout << "使用中 | " << durationMinutes() << " 分钟 | "
                  << feeYuan() << " 元\n";
        return;
    }

    endTime.show();
    std::cout << " | " << durationMinutes() << " 分钟 | " << feeYuan()
              << " 元\n";
}

// 遍历前 n 个元素；编号匹配时返回该数组元素的地址，否则返回 nullptr。
StudySession* findById(StudySession* a, int n, int id) {
    if (a == nullptr || n <= 0) {
        return nullptr;
    }
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

// 只读统计：已经结束的记录数量。
int countFinished(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

// 只读统计：前 n 条记录的费用之和。
int totalFee(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }

    int total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i].feeYuan();
    }
    return total;
}

namespace {

std::string seatTypeName(SeatType type) {
    switch (type) {
        case SeatType::Standard:
            return "标准座";
        case SeatType::Quiet:
            return "安静座";
    }
    return "未知";
}

void printCase(int number, const std::string& title) {
    std::cout << "\n[测试 " << number << "] " << title << "\n";
}

void printBool(bool value) {
    std::cout << (value ? "true" : "false");
}

void runTests() {
    std::cout << "自习室计费单 —— 第六章扩展项目\n";
    std::cout << "编译标准：C++17\n";

    printCase(1, "默认 Time 与 Time(8, 10)");
    const Time midnight;
    const Time morning(8, 10);
    std::cout << "默认 Time：";
    midnight.show();
    std::cout << " / " << midnight.toMinutes() << " 分钟\n";
    std::cout << "Time(8, 10)：";
    morning.show();
    std::cout << " / " << morning.toMinutes() << " 分钟\n";

    printCase(2, "新建但尚未结束的记录");
    const StudySession pending(
        303, SeatType::Standard, Time(10, 0), "Chen Ming");
    std::cout << "isFinished：";
    printBool(pending.isFinished());
    std::cout << "\ndurationMinutes：" << pending.durationMinutes() << "\n";
    std::cout << "feeYuan：" << pending.feeYuan() << "\n";
    std::cout << "show：";
    pending.show();

    printCase(3, "标准座 55 分钟与安静座 91 分钟");
    StudySession standard(101, SeatType::Standard, Time(8, 10), "张同学");
    const bool standardFinished = standard.finish(Time(9, 5));
    StudySession quiet(202, SeatType::Quiet, Time(9, 0), "李同学");
    const bool quietFinished = quiet.finish(Time(10, 31));
    std::cout << "标准座 finish：";
    printBool(standardFinished);
    std::cout << "，durationMinutes = " << standard.durationMinutes()
              << "，feeYuan = " << standard.feeYuan() << "\n";
    std::cout << "安静座 finish：";
    printBool(quietFinished);
    std::cout << "，durationMinutes = " << quiet.durationMinutes()
              << "，feeYuan = " << quiet.feeYuan() << "\n";

    printCase(4, "标准座 30 分钟与 31 分钟");
    StudySession thirtyMinutes(401, SeatType::Standard, Time(11, 0), "测试");
    thirtyMinutes.finish(Time(11, 30));
    StudySession thirtyOneMinutes(402, SeatType::Standard, Time(11, 0), "测试");
    thirtyOneMinutes.finish(Time(11, 31));
    std::cout << "30 分钟：durationMinutes = "
              << thirtyMinutes.durationMinutes()
              << "，feeYuan = " << thirtyMinutes.feeYuan() << "\n";
    std::cout << "31 分钟：durationMinutes = "
              << thirtyOneMinutes.durationMinutes()
              << "，feeYuan = " << thirtyOneMinutes.feeYuan() << "\n";

    printCase(5, "结束时间等于或早于开始时间，再改用合法时间");
    StudySession guarded(404, SeatType::Standard, Time(13, 0), "测试");
    const bool atStart = guarded.finish(Time(13, 0));
    const bool beforeStart = guarded.finish(Time(12, 59));
    std::cout << "等于开始时间：";
    printBool(atStart);
    std::cout << "；早于开始时间：";
    printBool(beforeStart);
    std::cout << "\n两次失败后：isFinished = ";
    printBool(guarded.isFinished());
    std::cout << "，durationMinutes = " << guarded.durationMinutes()
              << "，feeYuan = " << guarded.feeYuan() << "\n";

    const bool recovered = guarded.finish(Time(13, 30));
    std::cout << "改用合法结束时间 13:30：";
    printBool(recovered);
    std::cout << "，durationMinutes = " << guarded.durationMinutes()
              << "，feeYuan = " << guarded.feeYuan() << "\n";
    std::cout << "show：";
    guarded.show();

    printCase(6, "对已经结束的记录再次调用 finish");
    StudySession once(505, SeatType::Quiet, Time(14, 0), "测试");
    const bool firstFinish = once.finish(Time(14, 30));
    const int originalDuration = once.durationMinutes();
    const int originalFee = once.feeYuan();
    std::cout << "首次 finish(14:30)：";
    printBool(firstFinish);
    std::cout << "，结束时长为 " << originalDuration << " 分钟，费用为 "
              << originalFee << " 元\n";
    std::cout << "首次结算后 show：";
    once.show();

    const bool secondFinish = once.finish(Time(15, 0));
    std::cout << "再次 finish(15:00)：";
    printBool(secondFinish);
    std::cout << "，结束时长为 " << once.durationMinutes() << " 分钟，费用为 "
              << once.feeYuan() << " 元\n";
    std::cout << "再次调用后 show：";
    once.show();

    // 规定演示数据：三个不同编号的对象，保存在同一个对象数组中。
    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming"),
    };

    printCase(7, "在数组中查找首元素、尾元素和不存在的编号");
    StudySession* pHead = findById(records, 3, 101);
    StudySession* pTail = findById(records, 3, 303);
    StudySession* pMissing = findById(records, 3, 999);
    std::cout << "101：";
    if (pHead == &records[0]) {
        std::cout << "返回 &records[0]（匹配）\n";
    } else {
        std::cout << "返回地址错误\n";
    }
    std::cout << "303：";
    if (pTail == &records[2]) {
        std::cout << "返回 &records[2]（匹配）\n";
    } else {
        std::cout << "返回地址错误\n";
    }
    std::cout << "999：";
    if (pMissing == nullptr) {
        std::cout << "返回 nullptr\n";
    } else {
        std::cout << "返回值错误\n";
    }

    printCase(8, "通过 101 号记录的指针完成结算");
    StudySession* p = pHead;
    if (p == nullptr) {
        throw std::logic_error("测试 8 未找到编号 101 的记录");
    }

    // 在结算之前复制尚未结束的 101 号记录，供测试 10 使用。
    StudySession backup(*p);

    const bool pointerFinished = p->finish(Time(9, 5));
    std::cout << "p == &records[0]：";
    printBool(p == &records[0]);
    std::cout << "\np->finish(09:05)：";
    printBool(pointerFinished);
    std::cout << "\nrecords[0].isFinished：";
    printBool(records[0].isFinished());
    std::cout << "\nrecords[1].isFinished：";
    printBool(records[1].isFinished());
    std::cout << "，records[2].isFinished：";
    printBool(records[2].isFinished());
    std::cout << "\nrecords[0]：";
    records[0].show();
    std::cout << "其余记录保持未结束，只有 records[0] 被指针结算修改。\n";

    printCase(9, "显示全部记录并统计；n 为 0 的边界");
    records[1].finish(Time(10, 31));
    std::cout << "全部记录：\n";
    for (int i = 0; i < 3; ++i) {
        records[i].show();
    }
    std::cout << "已结束数量：" << countFinished(records, 3) << "\n";
    std::cout << "总费用：" << totalFee(records, 3) << " 元\n";
    std::cout << "汇总应为：已结束 2 条，使用中 1 条，总费用 16 元。\n";
    std::cout << "n = 0：countFinished = " << countFinished(records, 0)
              << "，totalFee = " << totalFee(records, 0) << " 元\n";

    printCase(10, "复制未结束的 101 号记录，再分别结算");
    const bool backupFinished = backup.finish(Time(8, 40));
    std::cout << "backup.finish(08:40)：";
    printBool(backupFinished);
    std::cout << "\n原记录 records[0]：durationMinutes = "
              << records[0].durationMinutes()
              << "，feeYuan = " << records[0].feeYuan() << " 元\n";
    std::cout << "副本 backup：durationMinutes = " << backup.durationMinutes()
              << "，feeYuan = " << backup.feeYuan() << " 元\n";
    std::cout << "原数组汇总仍为：已结束 " << countFinished(records, 3)
              << " 条，总费用 " << totalFee(records, 3)
              << " 元；backup 不加入原数组汇总。\n";
    std::cout << "原记录 show：";
    records[0].show();
    std::cout << "backup show：";
    backup.show();

    printCase(11, "姓名为 Chen Ming，读取并显示");
    records[2].setName("Chen Ming");
    std::cout << "getName()：[" << records[2].getName() << "]\n";
    std::cout << "姓名长度：" << records[2].getName().size()
              << "（空格计入，未被删除或截断）\n";
    std::cout << "show：";
    records[2].show();

    std::cout << "\n全部 11 项测试执行完毕，汇总为：已结束 2 条，使用中 1 条，"
                 "总费用 16 元。\n";
}

}  // namespace

int main() {
    try {
        runTests();
    } catch (const std::exception& error) {
        std::cerr << "程序异常：" << error.what() << std::endl;
        return 1;
    }

    return 0;
}
