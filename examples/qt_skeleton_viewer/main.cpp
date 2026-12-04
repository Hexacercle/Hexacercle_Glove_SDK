#include "hex_glove/hex_glove_api.h"
#include "hex_glove/hex_mocap_api.h"
#include "hex_glove/hex_external_api.h"
#include "hex_glove/hex_partner_api.h"
#include "hex_glove/hex_runtime_api.h"
#include "hex_glove/hex_pipeline_api.h"
#ifdef _WIN32
#include "hex_glove/hex_qt_fbx_view.h"
#else
#include "unity_mapping.h"
#endif
#include "../angle_output.h"
#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QByteArray>
#include <QComboBox>
#include <QDateTime>
#include <QElapsedTimer>
#include <QEvent>
#include <QFileInfo>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QScrollArea>
#include <QSplitter>
#include <QTabWidget>
#include <QTextOption>
#include <QSizePolicy>
#include <QShortcut>
#include <cmath>
#include <functional>
#include <utility>

namespace {
constexpr qint64 quickRTimeoutMs = 8000;
constexpr int renderIntervalMs = 16;
constexpr qint64 textIntervalMs = 100;
constexpr uint32_t udpBufferSize = 65508;

#ifdef Q_OS_WIN
class CtrlXFShortcut final : public QObject {
public:
    CtrlXFShortcut(QWidget& window, std::function<void()> trigger)
        : window_(window), trigger_(std::move(trigger)) {
        qApp->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject* receiver, QEvent* event) override {
        const auto type = event->type();
        if ((receiver == &window_ && type == QEvent::WindowDeactivate) ||
            (type == QEvent::ApplicationStateChange && qApp->applicationState() != Qt::ApplicationActive)) {
            xDown_ = fDown_ = latched_ = false;
            return false;
        }
        if (type != QEvent::KeyPress && type != QEvent::KeyRelease && type != QEvent::ShortcutOverride)
            return false;
        const auto* target = qobject_cast<QWidget*>(receiver);
        if (!target || target->window() != &window_) return false;
        auto* key = static_cast<QKeyEvent*>(event);
        const int code = key->key();
        if (code != Qt::Key_X && code != Qt::Key_F && code != Qt::Key_Control) return false;
        const auto* input = qobject_cast<const QLineEdit*>(target);
        const bool editing = input && !input->isReadOnly();
        const bool pressed = type != QEvent::KeyRelease;
        const bool control = code == Qt::Key_Control ? pressed : key->modifiers().testFlag(Qt::ControlModifier);
        const bool nextX = code == Qt::Key_X ? pressed : xDown_;
        const bool nextF = code == Qt::Key_F ? pressed : fDown_;
        const bool chord = control && nextX && nextF;

        // Qt's single-stroke shortcuts can claim Ctrl+X or Ctrl+F before KeyPress.
        // Claim the completing key only when the three-key chord will be used.
        if (type == QEvent::ShortcutOverride) {
            if (!editing && chord) {
                key->accept();
                return true;
            }
            return false;
        }
        if (key->isAutoRepeat()) return !editing && latched_ && chord;

        xDown_ = nextX;
        fDown_ = nextF;
        const bool risingEdge = chord && !latched_;
        latched_ = chord;
        if (editing || !chord) return false;
        if (risingEdge) trigger_();
        return true;
    }

private:
    QWidget& window_;
    std::function<void()> trigger_;
    bool xDown_ = false;
    bool fDown_ = false;
    bool latched_ = false;
};
#endif

struct ConnectionSelection {
    bool wired = false;
    QString receiver;
    QString left;
    QString right;

    bool operator==(const ConnectionSelection& other) const {
        return wired == other.wired && receiver == other.receiver
            && left == other.left && right == other.right;
    }

    QString description() const {
        if (!wired) return QStringLiteral("无线 · 接收器 %1").arg(receiver);
        const auto omitted = QStringLiteral("未选择");
        return QStringLiteral("有线 · 左手 %1 · 右手 %2")
            .arg(left.isEmpty() ? omitted : left, right.isEmpty() ? omitted : right);
    }
};

QString normalizedPort(QString port) {
    port = port.trimmed();
#ifdef Q_OS_WIN
    port = port.toUpper();
#endif
    return port;
}

QStringList availablePorts() {
    uint32_t required = 0;
    if (!hex_glove_list_ports(nullptr, 0, &required) || required < 2) return {};
    QByteArray names(int(required), '\0');
    if (!hex_glove_list_ports(names.data(), required, &required)) return {};
    auto ports = QString::fromUtf8(names.constData()).split('\n');
    ports.removeAll(QString());
    return ports;
}

struct ViewerSession {
    HexGloveHandle glove{};
    HexMocapHandle mocap{};
    HexExternalHandle external{};
    HexPartnerHandle partner{};

    ViewerSession() = default;
    ViewerSession(const ViewerSession&) = delete;
    ViewerSession& operator=(const ViewerSession&) = delete;
    ~ViewerSession() {
        if (partner) hex_partner_destroy(partner);
        if (external) hex_external_destroy(external);
        if (mocap) hex_mocap_destroy(mocap);
        if (glove) hex_glove_destroy(glove);
    }

    int initialize(const char* profile, bool oppositionAssist) {
        glove = hex_glove_create();
        if (!glove) return 2;
        mocap = hex_mocap_create(glove);
        if (!mocap) return 3;
#ifdef Q_OS_WIN
        const bool initialized = profile
            ? hex_mocap_profile_load(mocap, profile) != 0 : hex_qt_fbx_configure_default_model(mocap) != 0;
#else
        const bool initialized = profile
            ? hex_mocap_profile_load(mocap, profile) != 0 : installUnityMapping(mocap);
#endif
        if (!initialized || !hex_mocap_set_legacy_live_recovery(mocap, 1)) return 4;
#ifdef Q_OS_WIN
        if (!hex_mocap_set_opposition_assist_enabled(mocap, oppositionAssist ? 1 : 0)) return 4;
#else
        Q_UNUSED(oppositionAssist);
#endif
        external = hex_external_create(glove, mocap);
        return external ? 0 : 5;
    }

    void swap(ViewerSession& other) {
        std::swap(glove, other.glove);
        std::swap(mocap, other.mocap);
        std::swap(external, other.external);
        std::swap(partner, other.partner);
    }
};

QString phaseName(uint32_t phase) {
    const QStringList names{QStringLiteral("已停止"), QStringLiteral("搜索中"),
        QStringLiteral("连接中"), QStringLiteral("等待数据"), QStringLiteral("数据输出中"),
        QStringLiteral("数据中断"), QStringLiteral("重连中"), QStringLiteral("连接失败"),
        QStringLiteral("数据流已暂停")};
    return phase < uint32_t(names.size()) ? names[int(phase)] : QStringLiteral("未知状态");
}
QString operationName(uint32_t state) {
    const QStringList names{QStringLiteral("空闲"), QStringLiteral("进行中"),
        QStringLiteral("成功"), QStringLiteral("失败"), QStringLiteral("已取消")};
    return state < uint32_t(names.size()) ? names[int(state)] : QStringLiteral("未知");
}
QString errorName(uint32_t error) {
    const QStringList names{QStringLiteral("无"), QStringLiteral("参数无效"),
        QStringLiteral("结构大小不匹配"), QStringLiteral("接收器打开或探测失败，请检查串口、驱动或占用"),
        QStringLiteral("接收器连接丢失"), QStringLiteral("数据接收超时"), QStringLiteral("数据更新失败"),
        QStringLiteral("无法开始基准校准"), QStringLiteral("基准校准失败"), QStringLiteral("完整标定失败"),
        QStringLiteral("未找到校准档案"), QStringLiteral("校准档案保存失败"), QStringLiteral("校准档案加载失败"),
        QStringLiteral("尚未绑定接收器端口"), QStringLiteral("尚无新鲜数据帧"), QStringLiteral("协议数据编码失败"),
        QStringLiteral("串口不存在"), QStringLiteral("串口访问被拒绝或被占用"),
        QStringLiteral("串口配置失败"), QStringLiteral("启动流命令写入失败"),
        QStringLiteral("数据流命令写入失败")};
    return error < uint32_t(names.size()) ? names[int(error)]
        : QStringLiteral("未知错误（%1）").arg(error);
}
QString eventName(uint32_t kind) {
    const QStringList names{QStringLiteral("状态更新"), QStringLiteral("接收器已连接"),
        QStringLiteral("开始输出数据"), QStringLiteral("数据中断"), QStringLiteral("正在重连"),
        QStringLiteral("操作失败"), QStringLiteral("已断开连接"), QStringLiteral("校准档案已加载"),
        QStringLiteral("基准校准完成"), QStringLiteral("完整标定完成"), QStringLiteral("标定失败"),
        QStringLiteral("数据流已暂停"), QStringLiteral("数据流命令失败")};
    return kind < uint32_t(names.size()) ? names[int(kind)] : QStringLiteral("状态更新");
}
QString handNames(uint32_t mask) {
    if ((mask & 3u) == 3u) return QStringLiteral("双手");
    if (mask & 1u) return QStringLiteral("左手");
    if (mask & 2u) return QStringLiteral("右手");
    return QStringLiteral("无");
}

// Q17 uses only the claw endpoint on M7. The mask bits refer to poses, not hands.
bool endpointsCaptured(const HexMocapContactEndpointStatus& status, int layout) {
    return status.completed_mask == (layout == 7 ? 2u : 3u);
}

int endpointPercent(const HexMocapContactEndpointStatus& status, int layout) {
    if (endpointsCaptured(status, layout)) return 100;
    // phase_progress also runs during preparation. Count only held poses here.
    const float p = qBound(0.f, status.phase_progress, 1.f);
    if (layout == 7)
        return status.phase == HEX_MOCAP_ENDPOINT_CLAW ? qMin(99, int(100.f * p)) : 0;
    if (status.completed_mask & 1u)
        return status.phase == HEX_MOCAP_ENDPOINT_CLAW ? qMin(99, 50 + int(50.f * p)) : 50;
    return status.phase == HEX_MOCAP_ENDPOINT_PINCH ? qMin(49, int(50.f * p)) : 0;
}

QString endpointPrompt(const HexMocapContactEndpointStatus& status, int layout) {
    const bool clawOnly = layout == 7;
    // A hand that reaches a bilateral gate first must not advance on its own.
    if ((status.pending_mask & HEX_MOCAP_CAPTURE_WAIT_PARTNER)
            && status.phase != HEX_MOCAP_ENDPOINT_FAILED
            && status.phase != HEX_MOCAP_ENDPOINT_LITTLE_STANDARD) {
        if (endpointsCaptured(status, layout))
            return QStringLiteral("掐合已采集，等另一只手完成掐合");
        return clawOnly ? QStringLiteral("无需捏合，等另一只手完成捏合后再掐合")
                        : QStringLiteral("捏合已采集，等另一只手完成捏合后再掐合");
    }
    switch (status.phase) {
    case HEX_MOCAP_ENDPOINT_PREPARING:
        return clawOnly ? QStringLiteral("准备指尖掐合") : QStringLiteral("准备指腹捏合");
    case HEX_MOCAP_ENDPOINT_PINCH:
        return clawOnly ? QStringLiteral("采集阶段与 M7 不符，请检查 SDK 库") : QStringLiteral("指腹捏合，轻贴并保持");
    case HEX_MOCAP_ENDPOINT_CHANGE:
        return clawOnly ? QStringLiteral("采集阶段与 M7 不符，请检查 SDK 库") : QStringLiteral("捏合已保存，可以松开并换成指尖掐合");
    case HEX_MOCAP_ENDPOINT_CLAW: return QStringLiteral("指尖掐合，轻贴并保持");
    case HEX_MOCAP_ENDPOINT_READY:
    case HEX_MOCAP_ENDPOINT_VALIDATING:
        if (!endpointsCaptured(status, layout)) return QStringLiteral("等待姿态采集结果");
        return (clawOnly ? QStringLiteral("指尖掐合已采集") : QStringLiteral("捏合与掐合已采集"))
            + (status.phase == HEX_MOCAP_ENDPOINT_READY ? QStringLiteral("，等待验证") : QStringLiteral("，正在验证"));
    case HEX_MOCAP_ENDPOINT_LITTLE_STANDARD: return QStringLiteral("小指使用标准模型");
    case HEX_MOCAP_ENDPOINT_FAILED: return QStringLiteral("采集或验证暂停，请检查姿势后重试");
    default: return QStringLiteral("等待采集");
    }
}
} // namespace

class SkeletonCanvas : public QWidget {
public:
    // 待机姿态和实时姿态分别保存，避免把显示预览当成跟踪数据。
    HexMocapDisplayPose pose[2]{};
    HexMocapDisplayPose preview[2]{};
    bool streaming[2]{};
    bool hasBaseline[2]{};
    int parent[2][21]{};
    bool wristXyEnabled = false;
    bool viewBasisValid[2]{};
    HexMocapVec3 viewUp[2]{}, viewRight[2]{};
    SkeletonCanvas() {
#ifdef Q_OS_WIN
        setMinimumSize(280, 260);
#else
        setMinimumSize(440, 260);
#endif
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }
    static HexMocapVec3 subtract(HexMocapVec3 a,HexMocapVec3 b) {
        return {a.x-b.x,a.y-b.y,a.z-b.z};
    }
    static float dot(HexMocapVec3 a,HexMocapVec3 b) {
        return a.x*b.x+a.y*b.y+a.z*b.z;
    }
    static bool normalize(HexMocapVec3& v) {
        const float length=std::sqrt(dot(v,v));
        if(length<1e-5f) return false;
        v={v.x/length,v.y/length,v.z/length};
        return true;
    }
    void resetViewBasis() { viewBasisValid[0]=viewBasisValid[1]=false; }
    const HexMocapDisplayPose& visiblePose(int hand) const {
        return hasBaseline[hand] && pose[hand].tracked_mask ? pose[hand] : preview[hand];
    }
    bool frontViewBasis(int hand, const HexMocapDisplayPose& p,
                        HexMocapVec3& up, HexMocapVec3& right) const {
        const uint32_t required=(1u<<0)|(1u<<5)|(1u<<9)|(1u<<17);
        if((p.valid_mask&required)!=required) return false;
        // 每只手分别按实时掌面定正面：中指根部朝上，拇指朝画面外侧。
        up=subtract(p.world_position[9],p.world_position[0]);
        right=hand?subtract(p.world_position[5],p.world_position[17]):
                   subtract(p.world_position[17],p.world_position[5]);
        if(!normalize(up)) return false;
        const float along=dot(right,up);
        right={right.x-along*up.x,right.y-along*up.y,right.z-along*up.z};
        return normalize(right);
    }
    void captureViewBasis(int hand) {
        if(viewBasisValid[hand]) return;
        HexMocapVec3 up{},right{};
        if(!frontViewBasis(hand,visiblePose(hand),up,right)) return;
        viewUp[hand]=up; viewRight[hand]=right; viewBasisValid[hand]=true;
    }
    bool displayBasis(int hand, const HexMocapDisplayPose& pose,
                      HexMocapVec3& up, HexMocapVec3& right) {
        if (!wristXyEnabled) {
            if (frontViewBasis(hand, pose, up, right)) {
                viewUp[hand] = up;
                viewRight[hand] = right;
                viewBasisValid[hand] = true;
                return true;
            }
        }
        if (!viewBasisValid[hand]) return false;
        up = viewUp[hand];
        right = viewRight[hand];
        return true;
    }
protected:
    void paintEvent(QPaintEvent*) override {
        // SDK 给出 Unity 世界位置。锁定时以实时掌面正对画面，解锁时保持捕获的观察轴以显示腕部运动。
        QPainter painter(this);
        painter.fillRect(rect(), QColor(25, 29, 38));
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::white);
        painter.drawText(16, 25, wristXyEnabled ? "腕部 XY 已开启 · F5/F6 切换 · F8 正面" :
            "腕部 XY 已锁定 · F5/F6 切换 · F8 正面");
        for (int hand = 0; hand < 2; ++hand) {
            const auto& p = visiblePose(hand);
            const auto mask = p.tracked_mask ? p.tracked_mask : p.valid_mask;
            const QColor color = hand ? QColor(255, 171, 92) : QColor(89, 203, 255);
            const QPointF origin(width() * (hand ? .72 : .28), height() * .67);
            painter.setPen(color);
            painter.drawText(QPointF(origin.x() - 60, 52), hand ? "右手 · SDK 1" : "左手 · SDK 0");
            const QString tracking = p.tracked_mask
                ? (streaming[hand] ? QStringLiteral("正在跟踪") : QStringLiteral("等待新帧"))
                : (streaming[hand] && !hasBaseline[hand] ? QStringLiteral("等待 R 快速校准") : QStringLiteral("待机姿态"));
            painter.drawText(QPointF(origin.x() - 60, 72), tracking);
            if (!mask) continue;
            HexMocapVec3 up{}, right{};
            if (!displayBasis(hand, p, up, right)) continue;
            const double scale = qMin(qMin(1300.0, height() * 3.0), width() * 2.30);
            auto project = [&](int i) {
                const auto& v = p.world_position[i];
                const auto& palm = p.world_position[0];
                // 解锁后沿固定观察轴投影，保留腕部运动；锁定时使用当前掌面轴。
                const auto offset=subtract(v,palm);
                return QPointF(origin.x()+dot(offset,right)*scale,
                    origin.y()-dot(offset,up)*scale);
            };
            painter.setPen(QPen(color, 3));
            for (int i = 1; i < 21; ++i) {
                const int j = parent[hand][i];
                if (j < 0 || j >= 21) continue;
                if (!(mask & (1u << i)) || !(mask & (1u << j))) continue;
                painter.drawLine(project(j), project(i));
            }
            painter.setBrush(color);
            for (int i = 0; i < 21; ++i)
                if (mask & (1u << i)) painter.drawEllipse(project(i), 4, 4);
        }
    }
};

int main(int argc, char** argv) {
    // 解析串口、校准档案与可选的 CSV/JSON Lines 输出路径。
    QApplication app(argc, argv);
    ConnectionSelection initialConnection;
    const char* profile = nullptr;
    bool noProfile = false;
    const char* csv_path = nullptr;
    const char* jsonl_path = nullptr;
    for (int i = 1; i < argc; ++i) {
        const QString option = QString::fromUtf8(argv[i]);
        if (option == "--profile" && i + 1 < argc) profile = argv[++i];
        else if (option == "--no-profile") noProfile = true;
        else if (option == "--csv" && i + 1 < argc) csv_path = argv[++i];
        else if (option == "--jsonl" && i + 1 < argc) jsonl_path = argv[++i];
        else if (option == "--wired") {
            if (initialConnection.wired || i + 2 >= argc) {
                qWarning("--wired 需要两个不同的串口，顺序为左手、右手。");
                return 1;
            }
            initialConnection.wired = true;
            initialConnection.left = normalizedPort(QString::fromUtf8(argv[++i]));
            initialConnection.right = normalizedPort(QString::fromUtf8(argv[++i]));
        } else if (option == "--help" || option == "-h") {
            qInfo("用法：qt_skeleton_viewer [接收器串口 | --wired 左手串口 右手串口] "
                  "[--profile 校准文件 | --no-profile] [--csv 输出文件] [--jsonl 输出文件|-]");
            return 0;
        } else if (!option.startsWith('-') && initialConnection.receiver.isEmpty()) {
            initialConnection.receiver = normalizedPort(option);
        } else {
            qWarning("未知参数：%s", argv[i]);
            return 1;
        }
    }
    if (initialConnection.wired && (!initialConnection.receiver.isEmpty() ||
        initialConnection.left.isEmpty() || initialConnection.right.isEmpty() ||
        initialConnection.left == initialConnection.right ||
        initialConnection.left.startsWith('-') || initialConnection.right.startsWith('-'))) {
        qWarning("--wired 需要两个不同的串口，不能同时指定无线接收器串口。");
        return 1;
    }
    if (profile && noProfile) {
        qWarning("--profile 和 --no-profile 只能选择一个。");
        return 1;
    }
    AngleOutput angles;
    // AngleOutput 封装左右手 Hub 零位、逐帧角度和带时间戳的文件输出。
    if (!angles.open(csv_path, jsonl_path)) { qWarning("无法打开角度输出文件"); return 1; }
    ViewerSession session;
    bool oppositionAssist = false;
    const int initializationResult = session.initialize(profile, oppositionAssist);
    if (initializationResult) {
        if (profile && initializationResult == 4) qWarning("无法初始化校准文件：%s", profile);
        else qWarning("无法初始化手套会话和 Unity 骨架");
        return initializationResult;
    }
    auto& glove = session.glove;
    auto& mocap = session.mocap;
    auto& partner = session.partner;
    HexPartnerConfig cfg{}; cfg.struct_size = sizeof(cfg);
    if (!hex_partner_config_init(&cfg)) return 5;
    cfg.auto_detect = 0;
    if (profile || noProfile) cfg.auto_load_profile = 0;
    if (noProfile) {
        cfg.auto_save_profile = 0;
    } else {
        const QByteArray profileDir = (QCoreApplication::applicationDirPath() + "/profiles").toUtf8();
        qstrncpy(cfg.profile_dir_utf8, profileDir.constData(), sizeof(cfg.profile_dir_utf8));
    }
    ConnectionSelection activeConnection;
    QElapsedTimer clock;
    clock.start();
    QWidget window;
    window.resize(1180, 800);
    window.setMinimumSize(880, 620);
    window.setStyleSheet(QStringLiteral(
        "QWidget { font-size: 14px; }"
        "QGroupBox { font-weight: bold; border: 1px solid #d8dee7; border-radius: 6px; margin-top: 12px; padding: 12px 8px 8px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 4px; }"
        "QPushButton { min-height: 30px; padding: 2px 8px; }"
        "QPushButton#primary { background: #177f86; color: white; border: 1px solid #12666c; border-radius: 4px; }"
        "QTabWidget::pane { border: 1px solid #d8dee7; }"
        "QPlainTextEdit { background: #f7f9fc; border: none; padding: 8px; }"));
    auto* layout = new QHBoxLayout(&window);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(12);
    auto* sidebar = new QWidget;
    sidebar->setFixedWidth(224);
    auto* controls = new QVBoxLayout(sidebar);
    controls->setContentsMargins(0, 0, 0, 0);
    controls->setSpacing(10);
    auto* heading = new QLabel(QStringLiteral("手套控制"));
    heading->setStyleSheet("font-size: 20px; font-weight: bold; color: #12666c;");
    controls->addWidget(heading);
    auto* portLabel = new QLabel(QStringLiteral("未连接"));
    portLabel->setWordWrap(true);
    controls->addWidget(portLabel);
    auto* reconnect = new QPushButton(QStringLiteral("连接手套"));
    auto* streamButton = new QPushButton(QStringLiteral("暂停数据流"));
    auto* r = new QPushButton(QStringLiteral("R 快速校准（2 秒）"));
    auto* full = new QPushButton(QStringLiteral("开始七步校准"));
    full->setObjectName("primary");
    auto* retryContact = new QPushButton(QStringLiteral("重试当前对指"));
    auto* cancelR = new QPushButton(QStringLiteral("取消标定"));
    auto* retryR = new QPushButton(QStringLiteral("重新标定"));
    auto* saveProfile = new QPushButton(QStringLiteral("保存校准档案"));
    auto* loadProfile = new QPushButton(QStringLiteral("加载校准档案"));
    saveProfile->setEnabled(!noProfile);
    loadProfile->setEnabled(!noProfile);
    auto* angle_zero = new QPushButton(QStringLiteral("角度归零（手指伸直）"));
    auto* connectionGroup = new QGroupBox(QStringLiteral("设备连接"));
    auto* connectionLayout = new QVBoxLayout(connectionGroup);
    auto* connectionMode = new QComboBox;
    connectionMode->addItem(QStringLiteral("无线（单接收器）"));
    connectionMode->addItem(QStringLiteral("有线（双串口）"));
    connectionMode->setAccessibleName(QStringLiteral("连接方式"));
    connectionMode->setCurrentIndex(initialConnection.wired ? 1 : 0);
    connectionLayout->addWidget(connectionMode);
    auto makePortSelector = [&](const QString& labelText, const QString& initialPort) {
        auto* label = new QLabel(labelText);
        auto* selector = new QComboBox;
        selector->setEditable(true);
        selector->setInsertPolicy(QComboBox::NoInsert);
        selector->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        selector->setAccessibleName(labelText);
        selector->lineEdit()->setPlaceholderText(QStringLiteral("选择或输入串口"));
        selector->setEditText(initialPort);
        label->setBuddy(selector);
        connectionLayout->addWidget(label);
        connectionLayout->addWidget(selector);
        return std::pair{label, selector};
    };
    const auto [receiverLabel, receiverPort] = makePortSelector(
        QStringLiteral("无线接收器串口"), initialConnection.receiver);
    const auto [leftLabel, leftPort] = makePortSelector(QStringLiteral("左手串口"), initialConnection.left);
    const auto [rightLabel, rightPort] = makePortSelector(QStringLiteral("右手串口"), initialConnection.right);
    auto* refreshPortsButton = new QPushButton(QStringLiteral("刷新串口"));
    connectionLayout->addWidget(refreshPortsButton);
    connectionLayout->addWidget(reconnect);
    connectionLayout->addWidget(streamButton);
    auto refreshPorts = [&] {
        const auto names = availablePorts();
        for (auto* selector : {receiverPort, leftPort, rightPort}) {
            const auto current = selector->currentText();
            selector->clear();
            selector->addItems(names);
            selector->setCurrentIndex(selector->findText(current));
            selector->setEditText(current);
        }
    };
    auto showSelectedTransport = [&] {
        const bool wired = connectionMode->currentIndex() == 1;
        receiverLabel->setVisible(!wired);
        receiverPort->setVisible(!wired);
        leftLabel->setVisible(wired);
        leftPort->setVisible(wired);
        rightLabel->setVisible(wired);
        rightPort->setVisible(wired);
    };
    QObject::connect(connectionMode, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, showSelectedTransport);
    QObject::connect(refreshPortsButton, &QPushButton::clicked, &window, refreshPorts);
    refreshPorts();
    showSelectedTransport();
    controls->addWidget(connectionGroup);
    auto* calibrationGroup = new QGroupBox(QStringLiteral("姿态标定"));
    auto* calibrationLayout = new QGridLayout(calibrationGroup);
    calibrationLayout->addWidget(r, 0, 0, 1, 2);
    calibrationLayout->addWidget(full, 1, 0, 1, 2);
    calibrationLayout->addWidget(retryContact, 2, 0, 1, 2);
    calibrationLayout->addWidget(cancelR, 3, 0);
    calibrationLayout->addWidget(retryR, 3, 1);
    calibrationLayout->addWidget(angle_zero, 4, 0, 1, 2);
    auto* recapture = new QPushButton(QStringLiteral("重新采集当前手指"));
    recapture->setEnabled(false);
    calibrationLayout->addWidget(recapture, 5, 0, 1, 2);
    controls->addWidget(calibrationGroup);
    auto* profileGroup = new QGroupBox(QStringLiteral("校准档案"));
    auto* profileLayout = new QVBoxLayout(profileGroup);
    auto* profileSource = new QLabel(profile
        ? QStringLiteral("当前：%1").arg(QFileInfo(QString::fromUtf8(profile)).fileName())
        : noProfile ? QStringLiteral("Unity 初始映射 · 档案读写已停用")
                    : QStringLiteral("Unity 初始映射 · 等待串口档案"));
    const auto initialProfileSource = profileSource->text();
    profileSource->setWordWrap(true);
    profileLayout->addWidget(profileSource);
    profileLayout->addWidget(saveProfile);
    profileLayout->addWidget(loadProfile);
    controls->addWidget(profileGroup);
    auto* hint = new QLabel(QStringLiteral("七步校准先平放、伸直、握拳，再用拇指依次接触食指到小指。M7 只做指尖掐合。M11 先指腹捏合，再指尖掐合。请分别按每只手的提示操作。F5/F6 与 Unity F6 一样切换腕部 XY 同步。F8 按当前双手掌面重置正面视角。真实校准请先加载 Unity 导出的模型配置。"));
    hint->setWordWrap(true);
    hint->setStyleSheet("color: #606d7c; padding: 6px 2px;");
    controls->addWidget(hint);
    controls->addStretch();
    auto* sidebarScroll = new QScrollArea;
    sidebarScroll->setWidget(sidebar);
    sidebarScroll->setWidgetResizable(true);
    sidebarScroll->setFrameShape(QFrame::NoFrame);
    sidebarScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sidebarScroll->setFixedWidth(244);
    layout->addWidget(sidebarScroll);

    auto* right = new QVBoxLayout;
    right->setSpacing(10);
    layout->addLayout(right, 1);
    auto* status = new QLabel(QStringLiteral("正在连接手套，请稍候…"));
    status->setWordWrap(true);
    status->setTextFormat(Qt::PlainText);
    status->setStyleSheet("background: #e9f4f4; color: #164d52; padding: 10px; border-radius: 6px;");
    right->addWidget(status);
    auto* splitter = new QSplitter(Qt::Vertical);
    auto* canvas = new SkeletonCanvas;
#ifdef Q_OS_WIN
    auto* views = new QSplitter(Qt::Horizontal);
    auto* meshView = hex_qt_fbx_create(nullptr);
    auto addView = [&](const QString& title, QWidget* view) {
        auto* panel = new QGroupBox(title);
        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(6, 6, 6, 6);
        panelLayout->addWidget(view);
        views->addWidget(panel);
    };
    addView(QStringLiteral("SDK 骨骼线框"), canvas);
    if (meshView) {
        addView(QStringLiteral("FBX 手部模型"), meshView);
    } else {
        auto* unavailable = new QLabel(QStringLiteral("无法初始化 SDK 的 FBX 控件。"));
        unavailable->setAlignment(Qt::AlignCenter);
        addView(QStringLiteral("FBX 手部模型"), unavailable);
    }
    views->setChildrenCollapsible(false);
    views->setStretchFactor(0, 1);
    views->setStretchFactor(1, 1);
    views->setSizes({440, 440});
    splitter->addWidget(views);
#else
    splitter->addWidget(canvas);
#endif
    auto* outputTabs = new QTabWidget;
    outputTabs->setMinimumHeight(160);
    auto makeText = [] {
        auto* text = new QPlainTextEdit;
        text->setReadOnly(true);
        text->setWordWrapMode(QTextOption::WrapAnywhere);
        text->setMinimumWidth(0);
        return text;
    };
    auto* angle_text = makeText();
    const auto angleInstructions = QStringLiteral("完成基准校准后，伸直手指并点击左侧“角度归零”。\n角度单位：度。");
    angle_text->setPlainText(angleInstructions);
    bool angleSampleReady[2]{};
    bool showingAngleSamples = false;
    auto* calibrationText = new QLabel(QStringLiteral("双手平放、手指自然伸直后，点击左侧「R 快速校准」。"));
    calibrationText->setWordWrap(true);
    calibrationText->setTextFormat(Qt::PlainText);
    calibrationText->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    calibrationText->setStyleSheet("padding: 12px;");
    auto* calibrationScroll = new QScrollArea;
    calibrationScroll->setWidgetResizable(true);
    calibrationScroll->setWidget(calibrationText);
    calibrationScroll->setFrameShape(QFrame::NoFrame);
    auto* eventText = makeText();
    eventText->setMaximumBlockCount(300);
    auto* udpText = makeText();
    udpText->setLineWrapMode(QPlainTextEdit::NoWrap);
    const auto udpWaitingText = QStringLiteral("等待新鲜数据帧。协议原始字段名保持不变，便于与既有数据对接。");
    udpText->setPlainText(udpWaitingText);
    outputTabs->addTab(angle_text, QStringLiteral("实时角度"));
    outputTabs->addTab(calibrationScroll, QStringLiteral("标定进度"));
    outputTabs->addTab(eventText, QStringLiteral("事件记录"));
    outputTabs->addTab(udpText, QStringLiteral("协议原始数据"));
    splitter->addWidget(outputTabs);
    splitter->setChildrenCollapsible(false);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    splitter->setSizes({430, 240});
    right->addWidget(splitter, 1);
    auto notify = [&](const QString& message) {
        eventText->appendPlainText(QDateTime::currentDateTime().toString("HH:mm:ss") + "  " + message);
    };
    bool usesUnityDefaults = !profile;
    int inputLayouts[2] = {11, 11};
    int sevenLayouts[2] = {}; // Live layout at session start, independent of preview defaults.
    bool canvasDirty = true;
    auto redrawViews = [&] {
#ifdef Q_OS_WIN
        if (meshView) {
            for (int hand = 0; hand < 2; ++hand) {
                const auto& pose = canvas->visiblePose(hand);
                HexMocapVec3 up{}, right{};
                if (canvas->displayBasis(hand, pose, up, right))
                    hex_qt_fbx_set_pose_with_basis(meshView, hand, &pose, &up, &right);
                else
                    hex_qt_fbx_set_pose(meshView, hand, nullptr);
            }
        }
#endif
        canvas->update();
    };
    auto refreshPreviews = [&] {
        canvas->resetViewBasis();
        for (int hand = 0; hand < 2; ++hand) {
            HexMocapSkeletonDefinition model{};
            model.struct_size = sizeof(model);
            if (hex_mocap_get_skeleton_definition(mocap, hand, &model)) {
                for (int node = 0; node < 21; ++node)
                    canvas->parent[hand][node] = model.parent[node];
            }
            auto& preview = canvas->preview[hand];
            preview = {};
            preview.struct_size = sizeof(preview);
#ifdef Q_OS_WIN
            if (!usesUnityDefaults || !hex_qt_fbx_get_idle_pose(hand, &preview))
                hex_mocap_get_display_pose(mocap, hand, &preview);
#else
            if (usesUnityDefaults) applyUnityIdlePreview(hand, preview);
            else hex_mocap_get_display_pose(mocap, hand, &preview);
#endif
            preview.tracked_mask = 0;
            canvas->pose[hand] = {};
        }
        canvasDirty = true;
    };
    refreshPreviews();
    uint32_t quickRMask = 0;
    qint64 quickRDeadline = 0;
    auto finishQuickR = [&](const QString& message) {
        quickRMask = 0;
        r->setEnabled(true);
        calibrationText->setText(message);
        notify(message);
    };
    auto cancelQuickR = [&](const QString& message) {
        if (!quickRMask) return;
        hex_mocap_cancel_r(mocap);
        finishQuickR(message);
    };
    bool sevenActive = false;
    bool sevenSaved = false;
    bool sevenFinished = false;
    bool sevenFailureNotified = false;
    QString profileSaveResult;
    auto saveBoundProfile = [&] {
        uint32_t size = 0;
        QString path;
        if (hex_partner_profile_path(partner, nullptr, 0, &size) && size > 1 && size <= 65536) {
            QByteArray utf8(int(size), '\0');
            if (hex_partner_profile_path(partner, utf8.data(), size, &size))
                path = QString::fromUtf8(utf8.constData());
        }
        const bool hadFull = !path.isEmpty() && QFileInfo(path).exists();
        const bool saved = hex_partner_profile_save(partner) != 0;
        if (saved) {
            profileSaveResult = QStringLiteral("完整档案和同名 .board.hxb 板端包已保存。");
        } else if (!path.isEmpty() && !hadFull && QFileInfo(path).isFile()) {
            profileSaveResult = QStringLiteral("未完成成对保存。检测到新完整档案，请保留并验证该文件，再重建板端包。");
        } else {
            profileSaveResult = QStringLiteral("未完成成对保存。请检查端口绑定、目录写权限及板端包大小。已有文件可能仍是旧版。");
        }
        if (!path.isEmpty()) profileSaveResult += QStringLiteral("\n完整档案路径 %1").arg(path);
        if (sevenFinished) sevenSaved = saved;
        return saved;
    };
#ifdef Q_OS_WIN
    CtrlXFShortcut oppositionShortcut(window, [&] {
        if (quickRMask || sevenActive) {
            notify(QStringLiteral("校准期间无法切换对指吸附。"));
            return;
        }
        const bool enabled = !oppositionAssist;
        if (!hex_mocap_set_opposition_assist_enabled(mocap, enabled ? 1 : 0)) {
            notify(QStringLiteral("对指吸附设置失败，请检查 SDK 会话。"));
            return;
        }
        oppositionAssist = enabled;
        notify(enabled ? QStringLiteral("双手对指吸附已开启。") : QStringLiteral("双手对指吸附已关闭。"));
    });
#endif
    uint32_t eventSequence = 0;
    const QStringList sevenTitles{QStringLiteral("平放校准"), QStringLiteral("四指伸直"),
        QStringLiteral("四指握拳"), QStringLiteral("拇指与食指"), QStringLiteral("拇指与中指"),
        QStringLiteral("拇指与无名指"), QStringLiteral("拇指与小指")};
    auto selectedConnection = [&] {
        ConnectionSelection selection;
        selection.wired = connectionMode->currentIndex() == 1;
        if (selection.wired) {
            selection.left = normalizedPort(leftPort->currentText());
            selection.right = normalizedPort(rightPort->currentText());
        } else {
            selection.receiver = normalizedPort(receiverPort->currentText());
        }
        return selection;
    };
    auto createPartner = [&](ViewerSession& target, const ConnectionSelection& selection) {
        auto portConfig = cfg;
        const auto preferredPort = (selection.wired ? selection.left : selection.receiver).toUtf8();
        if (size_t(preferredPort.size()) >= sizeof(portConfig.preferred_port_utf8))
            return HexPartnerHandle{};
        qstrncpy(portConfig.preferred_port_utf8, preferredPort.constData(), sizeof(portConfig.preferred_port_utf8));
        if (selection.wired) {
            const auto right = selection.right.toUtf8();
            return hex_partner_create_wired(target.glove, target.mocap, target.external,
                                            &portConfig, preferredPort.constData(), right.constData());
        }
        return hex_partner_create(target.glove, target.mocap, target.external, &portConfig);
    };
    auto startConnection = [&](const ConnectionSelection& selection) {
        QString error;
        if (selection.wired && (selection.left.isEmpty() || selection.right.isEmpty()))
            error = QStringLiteral("请选择左手和右手串口。");
        else if (selection.wired && selection.left == selection.right)
            error = QStringLiteral("左右手有线串口必须不同。");
        else if (!selection.wired && selection.receiver.isEmpty())
            error = QStringLiteral("请选择无线接收器串口。");
        if (!error.isEmpty()) {
            notify(error);
            outputTabs->setCurrentIndex(2);
            return false;
        }

        // 不同端口组合使用独立解算会话，避免沿用上一台设备的佩戴零位。
        if ((activeConnection.wired || !activeConnection.receiver.isEmpty()) &&
            !(activeConnection == selection)) {
            ViewerSession next;
            if (next.initialize(profile, oppositionAssist) || !(next.partner = createPartner(next, selection)) ||
                !hex_partner_connect(next.partner, clock.elapsed())) {
                notify(QStringLiteral("无法初始化所选串口会话，请检查端口和校准档案。"));
                outputTabs->setCurrentIndex(2);
                return false;
            }
            session.swap(next);
            usesUnityDefaults = !profile;
            inputLayouts[0] = inputLayouts[1] = 11;
            for (int hand = 0; hand < 2; ++hand) {
                canvas->streaming[hand] = canvas->hasBaseline[hand] = false;
                angles.reset(hand);
            }
            eventSequence = 0;
            sevenActive = sevenSaved = sevenFinished = sevenFailureNotified = false;
            profileSource->setText(initialProfileSource);
            calibrationText->setText(QStringLiteral("双手平放、手指自然伸直后，点击左侧「R 快速校准」。"));
            refreshPreviews();
        } else {
            if (!partner) partner = createPartner(session, selection);
            if (!partner || !hex_partner_connect(partner, clock.elapsed())) {
                if (partner) {
                    hex_partner_destroy(partner);
                    partner = nullptr;
                    eventSequence = 0;
                }
                notify(QStringLiteral("无法启动所选串口会话。"));
                outputTabs->setCurrentIndex(2);
                return false;
            }
        }
        activeConnection = selection;
        notify(QStringLiteral("正在连接 %1").arg(activeConnection.description()));
        return true;
    };
    auto updateConnectionControls = [&](const HexPartnerStatus& current) {
        const bool active = current.phase != HEX_PARTNER_STOPPED && current.phase != HEX_PARTNER_FAILED;
        const bool connected = current.phase == HEX_PARTNER_WAITING_DATA
            || current.phase == HEX_PARTNER_STREAMING || current.phase == HEX_PARTNER_STREAM_PAUSED
            || current.phase == HEX_PARTNER_DATA_INTERRUPTED;
        const bool calibrating = sevenActive || quickRMask;
        connectionMode->setEnabled(!active);
        receiverPort->setEnabled(!active);
        leftPort->setEnabled(!active);
        rightPort->setEnabled(!active);
        refreshPortsButton->setEnabled(!active);
        reconnect->setText(active ? QStringLiteral("断开连接") : QStringLiteral("连接手套"));
        portLabel->setText(active ? activeConnection.description() : QStringLiteral("未连接"));
        streamButton->setEnabled(connected && !calibrating);
        r->setEnabled(current.streaming_hand_mask && !calibrating);
        full->setEnabled(current.streaming_hand_mask && !calibrating);
        retryContact->setEnabled(sevenActive);
        if (!sevenActive) recapture->setEnabled(false);
        cancelR->setEnabled(calibrating);
        retryR->setEnabled(current.streaming_hand_mask && !quickRMask);
        saveProfile->setEnabled(!noProfile && connected && !calibrating);
        loadProfile->setEnabled(!noProfile && connected && !calibrating);
        angle_zero->setEnabled(current.streaming_hand_mask && !calibrating);
    };
    auto beginSeven = [&] {
        if (quickRMask) { notify(QStringLiteral("请先完成或取消 R 快速校准")); return; }
        outputTabs->setCurrentIndex(1);
        HexPartnerStatus current{}; current.struct_size=sizeof(current);
        hex_partner_get_status(partner,&current);
        const uint32_t mask=current.streaming_hand_mask & 3u;
        if (!mask) { notify(QStringLiteral("没有有效手套数据，无法开始七步校准")); return; }
        for (int h=0; h<2; ++h) if (mask & (1u << h)) {
            HexMocapHandDriverState driver{};
            driver.struct_size = sizeof(driver);
            if (!hex_mocap_get_hand_driver_state(mocap, h, &driver) ||
                (driver.layout != 7 && driver.layout != 11)) {
                notify(QStringLiteral("尚未识别%1布局，请确认数据正常后重试。").arg(handNames(1u << h)));
                return;
            }
            sevenLayouts[h] = driver.layout;
        }
        if (!hex_mocap_seven_step_begin_endpoints(mocap, int(mask))) {
            notify(QStringLiteral("七步校准无法开始。请确认所选手持续输出 M7 或 M11 数据，并使用对应的骨架映射。"));
            return;
        }
        for(int h=0;h<2;++h) if(mask&(1u<<h)) {
            HexMocapContactQuality quality{}; quality.struct_size=sizeof(quality);
            bool compatible = hex_mocap_get_contact_quality(mocap,h,&quality) != 0;
            HexMocapContactEndpointStatus status{};
            status.struct_size = sizeof(status);
            compatible = compatible && quality.version == 17
                && hex_mocap_get_contact_endpoint_status(mocap, h, &status) && status.version == 1;
            if (!compatible) {
                hex_mocap_seven_step_cancel(mocap);
                notify(QStringLiteral("校准状态版本不匹配，请使用本平台随包提供的库。"));
                return;
            }
        }
        sevenActive=true; sevenSaved=false; sevenFinished=false; sevenFailureNotified=false;
        for(int h=0;h<2;++h) if(mask&(1u<<h)) angles.reset(h);
        notify(QStringLiteral("已启动七步校准：%1")
            .arg(handNames(mask)));
    };
    QObject::connect(r, &QPushButton::clicked, [&] {
        if (sevenActive) { notify(QStringLiteral("请先完成或取消七步校准")); return; }
        if (quickRMask) return;
        outputTabs->setCurrentIndex(1);
        HexPartnerStatus current{}; current.struct_size = sizeof(current);
        hex_partner_get_status(partner, &current);
        const uint32_t mask = current.streaming_hand_mask & 3u;
#ifdef Q_OS_WIN
        const bool started = hex_qt_fbx_start_quick_r(mocap, int(mask)) != 0;
#else
        const bool started = mask && hex_mocap_start_r_capture_remount(mocap, int(mask), 2.0f);
#endif
        if (!started) {
            finishQuickR(QStringLiteral("无法开始 R 快速校准，请等到手套输出有效数据后重试。"));
            return;
        }
        sevenFinished = false;
        quickRMask = mask;
        quickRDeadline = clock.elapsed() + quickRTimeoutMs;
        r->setEnabled(false);
        calibrationText->setText(QStringLiteral("R 快速校准 · %1 · 0%\n请平放手掌、自然伸直手指并保持不动。").arg(handNames(mask)));
        notify(QStringLiteral("已开始采集%1的佩戴零位").arg(handNames(mask)));
    });
    QObject::connect(full, &QPushButton::clicked, [&] { if(!sevenActive) beginSeven(); });
    QObject::connect(cancelR, &QPushButton::clicked, [&] {
        if (sevenActive) {
            if (!hex_mocap_seven_step_cancel(mocap)) { notify(QStringLiteral("七步校准取消失败，请勿保存")); return; }
            sevenActive=false;
            notify(QStringLiteral("七步校准已取消；本轮数据回滚。再次采集前请重新进行基准校准。"));
        } else {
            cancelQuickR(QStringLiteral("R 快速校准已取消。"));
        }
    });
    QObject::connect(retryR, &QPushButton::clicked, [&] {
        if (sevenActive) {
            if (!hex_mocap_seven_step_cancel(mocap)) { notify(QStringLiteral("无法回滚当前校准")); return; }
            sevenActive=false;
        }
        beginSeven();
    });
    QObject::connect(retryContact, &QPushButton::clicked, [&] {
        if(!sevenActive) return;
        HexMocapSevenStepState state{}; state.struct_size=sizeof(state);
        if(hex_mocap_seven_step_get_state(mocap,&state) && state.step>=4 && state.step<=7 &&
           hex_mocap_contact_retry(mocap,int(state.hand_mask))) {
            sevenFailureNotified=false;
            notify(QStringLiteral("已重试当前对指动作：%1").arg(handNames(state.hand_mask)));
        }
    });
    QObject::connect(recapture, &QPushButton::clicked, &window, [&] {
        HexMocapSevenStepState state{};
        state.struct_size = sizeof(state);
        if (sevenActive && hex_mocap_seven_step_get_state(mocap, &state)
            && hex_mocap_contact_recapture(mocap, int(state.hand_mask))) {
            sevenFailureNotified = false;
            notify(QStringLiteral("请按每只手的提示重新采集当前手指。"));
        }
    });
    QObject::connect(saveProfile, &QPushButton::clicked, [&] {
        if (sevenActive || quickRMask) { notify(QStringLiteral("请等待校准完成后再保存")); return; }
        saveBoundProfile();
        notify(profileSaveResult);
    });
    QObject::connect(loadProfile, &QPushButton::clicked, [&] {
        if (sevenActive || quickRMask) { notify(QStringLiteral("请先完成或取消校准，再加载档案")); return; }
        if(hex_partner_profile_load(partner)) {
            notify(QStringLiteral("校准档案已加载，下一帧将按双手掌面重新对齐观察方向"));
        } else notify(QStringLiteral("校准档案加载失败"));
    });
    QObject::connect(reconnect, &QPushButton::clicked, [&] {
        HexPartnerStatus current{}; current.struct_size = sizeof(current);
        if (partner) hex_partner_get_status(partner, &current);
        if (!partner || current.phase == HEX_PARTNER_STOPPED || current.phase == HEX_PARTNER_FAILED) {
            startConnection(selectedConnection());
        } else {
            cancelQuickR(QStringLiteral("连接已断开，R 快速校准已取消。"));
            if (sevenActive) { hex_mocap_seven_step_cancel(mocap); sevenActive = false; }
            hex_partner_disconnect(partner);
            canvas->resetViewBasis();
        }
        current = {};
        current.struct_size = sizeof(current);
        if (partner) hex_partner_get_status(partner, &current);
        updateConnectionControls(current);
    });
    QObject::connect(streamButton, &QPushButton::clicked, [&] {
        HexPartnerStatus current{}; current.struct_size=sizeof(current);
        if(!hex_partner_get_status(partner,&current)) return;
        if(sevenActive || quickRMask){notify(QStringLiteral("校准期间不能暂停数据流"));return;}
        if(!hex_partner_stream_control(partner,current.stream_requested?0:1))
            notify(QStringLiteral("数据流命令失败：%1").arg(errorName(HEX_PARTNER_STREAM_COMMAND_FAILED)));
        else notify(current.stream_requested?QStringLiteral("已发送暂停数据流命令"):QStringLiteral("已发送恢复数据流命令，等待新帧"));
    });
    auto toggleWristXY = [&] {
        if (quickRMask || sevenActive) { notify(QStringLiteral("请等待校准结束后再切换腕部同步")); return; }
        // Unity 的 F6 直接修改每只手 pipeline 的腕部节点 sync_axis_mask 低两位。
        // 保留其他配置位和所有模型参数，且两只手要同时修改成功。
        HexMocapPipelineConfig configs[2]{};
        bool allEnabled = true;
        for (int h = 0; h < 2; ++h) {
            configs[h].struct_size = sizeof(configs[h]);
            if (!hex_mocap_get_pipeline_config(mocap, h, &configs[h])) {
                notify(QStringLiteral("无法读取腕部配置，请检查 SDK 库")); return;
            }
            allEnabled &= (configs[h].model_driver.node[0].sync_axis_mask & 3u) == 3u;
        }
        const bool enable = !allEnabled;
        for (int h = 0; h < 2; ++h) {
            auto next = configs[h];
            auto& mask = next.model_driver.node[0].sync_axis_mask;
            mask = enable ? mask | 3u : mask & ~3u;
            if (!hex_mocap_set_pipeline_config(mocap, h, &next)) {
                for (int restored = 0; restored < h; ++restored)
                    hex_mocap_set_pipeline_config(mocap, restored, &configs[restored]);
                notify(QStringLiteral("腕部 XY 设置失败，已尝试恢复原配置")); return;
            }
        }
        if (enable) {
            // 从当前正面掌心视角开始显示后续腕部运动。
            canvas->resetViewBasis();
            for(int h=0;h<2;++h) canvas->captureViewBasis(h);
        }
        canvas->wristXyEnabled = enable;
        redrawViews();
        notify(enable ? QStringLiteral("腕部 XY 同步已开启") : QStringLiteral("腕部 XY 同步已锁定"));
    };
    auto* wristShortcutF5 = new QShortcut(QKeySequence(Qt::Key_F5), &window);
    auto* wristShortcutF6 = new QShortcut(QKeySequence(Qt::Key_F6), &window);
    QObject::connect(wristShortcutF5, &QShortcut::activated, toggleWristXY);
    QObject::connect(wristShortcutF6, &QShortcut::activated, toggleWristXY);
    auto* frontShortcutF8 = new QShortcut(QKeySequence(Qt::Key_F8), &window);
    QObject::connect(frontShortcutF8, &QShortcut::activated, [&] {
        canvas->resetViewBasis();
        for(int h=0;h<2;++h) canvas->captureViewBasis(h);
        redrawViews();
        notify(QStringLiteral("已按当前双手掌面重置正面视角（F8）"));
    });
    QObject::connect(angle_zero, &QPushButton::clicked, [&] {
        if (sevenActive) { notify(QStringLiteral("请先完成或取消七步校准")); return; }
        outputTabs->setCurrentIndex(0);
        // 用户确认手指伸直后，分别校准 Hub 与 finger[5][4] 精确角零位。
        if (quickRMask) { angle_text->setPlainText("请等待 R 快速校准完成。"); return; }
        int done = 0;
        for (int h = 0; h < 2; ++h) {
            if (!canvas->streaming[h] || !canvas->hasBaseline[h]) continue;
            HexMocapDisplayPose pose{};
            pose.struct_size = sizeof(pose);
            if (hex_mocap_get_display_pose(mocap, h, &pose) && angles.calibrate(h, pose)) {
                hex_mocap_calibrate_angles(mocap, 1 << h);
                angleSampleReady[h] = false;
                ++done;
            }
        }
        showingAngleSamples = false;
        angle_text->setPlainText(done ? QString("已完成 %1 只手的角度归零。").arg(done)
                                 : "请先完成 R 快速校准并确认手部正在跟踪。");
    });
    qint64 nextTextUpdate = 0;
    qint64 nextUdpPreview = 0;
    uint32_t previousPhase = UINT32_MAX;
    uint32_t previousStreamingMask = 0;
    QByteArray udpPayload(int(udpBufferSize), '\0');
    QObject::connect(outputTabs, &QTabWidget::currentChanged, &window, [&](int) {
        nextTextUpdate = 0;
        nextUdpPreview = 0;
    });
    QTimer renderTimer;
    QObject::connect(&renderTimer, &QTimer::timeout, &window, [&] {
        if (canvasDirty) {
            canvasDirty = false;
            redrawViews();
        }
    });
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        if (!partner) return;
        // 设备采样保持独立节奏；文字和画布按显示频率刷新。
        const qint64 now = clock.elapsed();
        HexPartnerStatus current{}; current.struct_size = sizeof(current);
        hex_partner_tick(partner, now);
        hex_partner_get_status(partner, &current);
        const bool phaseChanged = current.phase != previousPhase;
        const bool streamingChanged = current.streaming_hand_mask != previousStreamingMask;
        const bool refreshText = phaseChanged || streamingChanged || now >= nextTextUpdate;
        const bool refreshCalibration = refreshText && outputTabs->currentWidget() == calibrationScroll;
        const bool refreshAngles = refreshText && outputTabs->currentWidget() == angle_text;
        if (refreshText) nextTextUpdate = now + textIntervalMs;
        if (phaseChanged && (current.phase == HEX_PARTNER_STOPPED || current.phase == HEX_PARTNER_FAILED)) {
            canvas->pose[0]={}; canvas->pose[1]={};
            canvas->resetViewBasis();
            canvasDirty = true;
        }
        if (phaseChanged || streamingChanged) {
            if (!current.streaming_hand_mask) {
                angle_text->setPlainText(QStringLiteral("当前没有实时手部数据，请检查连接。"));
                udpText->setPlainText(QStringLiteral("数据输出已暂停，等待手套恢复连接。"));
                showingAngleSamples = false;
            } else if (!previousStreamingMask) {
                angle_text->setPlainText(angleInstructions);
                udpText->setPlainText(udpWaitingText);
                nextUdpPreview = 0;
            }
        }
        previousPhase = current.phase;
        previousStreamingMask = current.streaming_hand_mask;
        if (quickRMask) {
            HexMocapRCaptureInfo capture{};
            capture.struct_size = sizeof(capture);
            if (current.phase == HEX_PARTNER_STOPPED || current.phase == HEX_PARTNER_RETRYING ||
                current.phase == HEX_PARTNER_FAILED) {
                cancelQuickR(QStringLiteral("连接已中断，本次 R 快速校准已取消。"));
            } else if (!hex_mocap_get_r_capture_info(mocap, &capture)) {
                cancelQuickR(QStringLiteral("无法读取 R 快速校准进度，请重试。"));
            } else if (capture.state == HEX_MOCAP_R_COMPLETE && capture.hand_mask == int(quickRMask)) {
                for (int hand = 0; hand < 2; ++hand) {
                    if (!(quickRMask & (1u << hand))) continue;
                    angles.reset(hand);
                    angleSampleReady[hand] = false;
                    canvas->viewBasisValid[hand] = false;
                }
                canvasDirty = true;
                showingAngleSamples = false;
                angle_text->setPlainText(QStringLiteral("佩戴零位已更新。查看实时角度前，请伸直手指并点击「角度归零」。"));
                if (noProfile) {
                    finishQuickR(QStringLiteral("R 快速校准完成，新的手掌和手指零位已在本次会话生效。"));
                } else {
                    saveBoundProfile();
                    finishQuickR(QStringLiteral("R 快速校准完成，佩戴零位已在本次会话生效。") + profileSaveResult);
                }
            } else if (capture.state != HEX_MOCAP_R_SAMPLING || now >= quickRDeadline) {
                cancelQuickR(QStringLiteral("R 快速校准未完成。请检查手套连接，平放手掌后重试。"));
            } else if (refreshCalibration) {
                const auto progressText = QStringLiteral("R 快速校准 · %1 · %2%\n请平放手掌、自然伸直手指并保持不动。")
                    .arg(handNames(quickRMask)).arg(capture.progress * 100.f, 0, 'f', 0);
                if (calibrationText->text() != progressText) calibrationText->setText(progressText);
            }
        }
        if (refreshText) {
            HexMocapPipelineConfig wristConfig{};
            wristConfig.struct_size = sizeof(wristConfig);
            if (hex_mocap_get_pipeline_config(mocap, 0, &wristConfig)) {
                const bool enabled = (wristConfig.model_driver.node[0].sync_axis_mask & 3u) == 3u;
                if (canvas->wristXyEnabled != enabled) {
                    canvas->wristXyEnabled = enabled;
                    canvasDirty = true;
                }
            }
        }
        if(sevenActive && (current.phase==HEX_PARTNER_STOPPED || current.phase==HEX_PARTNER_RETRYING || current.phase==HEX_PARTNER_FAILED)) {
            hex_mocap_seven_step_cancel(mocap);
            sevenActive=false;
            notify(QStringLiteral("连接已重建或断开，本轮七步校准未完成，请重新开始"));
        }
        if (sevenActive) {
            HexMocapSevenStepState seven{}; seven.struct_size=sizeof(seven);
            if (!hex_mocap_seven_step_get_state(mocap,&seven)) {
                if (refreshCalibration) calibrationText->setText(QStringLiteral("无法读取七步校准状态，请检查 SDK 库"));
            } else {
                recapture->setEnabled(seven.state == 4 && seven.step >= 4 && seven.step <= 7);
                if (refreshCalibration) {
                    const int step=qBound(1,int(seven.step),7);
                    QString prompt;
                    if(step==1) prompt=QStringLiteral("%1手肘放于桌面，五指自然放松伸直并保持不动。").arg(handNames(seven.hand_mask));
                    else if(step==2) prompt=QStringLiteral("四指伸直，拇指靠在手侧，保持不动。");
                    else if(step==3) prompt=QStringLiteral("四指握拳，拇指伸直并尽量向外张开，保持不动。");
                    else prompt=QStringLiteral("请按各手提示操作。等另一只手时无需重试。所有参与的手采集完成后，SDK 会验证并自动推进。");
                    QStringList handProgress;
                    float total=0.f; int count=0;
                    for(int h=0;h<2;++h) if(seven.hand_mask&(1u<<h)) {
                        if (step >= 4) {
                            HexMocapContactEndpointStatus endpoint{};
                            endpoint.struct_size = sizeof(endpoint);
                            ++count;
                            const int handLayout = sevenLayouts[h];
                            const QString label = QStringLiteral("%1 M%2").arg(handNames(1u << h)).arg(handLayout);
                            if (seven.state == 2) {
                                total += 100.f;
                                handProgress << label + QStringLiteral(" · 校准完成");
                            } else if (hex_mocap_get_contact_endpoint_status(mocap, h, &endpoint)
                                       && endpoint.finger == step-4) {
                                const int percent = endpointPercent(endpoint, handLayout);
                                total += percent;
                                handProgress << QStringLiteral("%1 · %2（%3%）")
                                    .arg(label).arg(endpointPrompt(endpoint, handLayout)).arg(percent);
                            } else {
                                handProgress << label + QStringLiteral(" · 等待当前手指状态");
                            }
                            continue;
                        }
                        total+=100.f*qBound(0.f,seven.progress,1.f); ++count;
                        handProgress << QStringLiteral("%1 M%2").arg(handNames(1u << h)).arg(sevenLayouts[h]);
                    }
                    const int percent = count ? int(total/count) : 0;
                    const auto progressText = QStringLiteral("七步校准 · %1（%2/7）\n本步采集进度 %3%\n%4\n\n%5\n\n%6")
                        .arg(sevenTitles[step-1]).arg(step).arg(percent)
                        .arg(handProgress.join("\n")).arg(prompt)
                        .arg(seven.state==2?QStringLiteral("完成"):seven.state==4?QStringLiteral("采集或验证暂停，请检查姿势后重试"):QStringLiteral("校准进行中"));
                    if (calibrationText->text() != progressText) calibrationText->setText(progressText);
                }
                if(seven.state==2) {
                    sevenActive=false;
                    sevenFinished=true;
                    if(noProfile) notify(QStringLiteral("七步校准完成，本次会话已生效。"));
                    else if (!sevenSaved) {
                        saveBoundProfile();
                        notify(QStringLiteral("七步校准完成。") + profileSaveResult);
                    }
                } else if(seven.state==4 && !sevenFailureNotified) {
                    sevenFailureNotified=true;
                    notify(QStringLiteral("七步校准失败或采样不足，请重新校准"));
                }
            }
        } else if(sevenFinished && refreshCalibration) {
            const auto completion = noProfile ? QStringLiteral("七步校准已完成，本次会话已生效。")
                : QStringLiteral("七步校准已完成，本次会话已生效。\n") + profileSaveResult;
            if (calibrationText->text() != completion) calibrationText->setText(completion);
        }
        HexPartnerEvent event{}; event.struct_size = sizeof(event);
        while (hex_partner_get_event(partner, eventSequence, &event) == 1) {
            eventSequence = event.sequence;
            if (event.kind == HEX_PARTNER_EVENT_PROFILE_LOADED) {
                usesUnityDefaults = false;
                profileSource->setText(QStringLiteral("当前档案：%1").arg(activeConnection.description()));
                refreshPreviews();
                for (int hand = 0; hand < 2; ++hand) angles.reset(hand);
            }
            notify(QStringLiteral("%1 · 操作 %2 · %3")
                .arg(eventName(event.kind)).arg(event.operation_sequence)
                .arg(event.error ? errorName(event.error) : QStringLiteral("成功")));
        }
        // 与原 Unity 广播字段保持一致：0 角度、1 姿态、2 位置、3 旋转。
        // 此处只预览编码结果；网络发送需由应用自行实现。
        if (current.fresh_hand_mask && outputTabs->currentWidget() == udpText && now >= nextUdpPreview) {
            nextUdpPreview = now + textIntervalMs;
            bool preciseAnglesReady = !(current.fresh_hand_mask & quickRMask);
            for (int hand = 0; hand < 2; ++hand) {
                if (!(current.fresh_hand_mask & (1u << hand))) continue;
                HexAnglesSnapshot snapshot{};
                snapshot.struct_size = sizeof(snapshot);
                if (!hex_mocap_get_precise_angles(mocap, hand, &snapshot)) {
                    preciseAnglesReady = false;
                    break;
                }
            }
            const auto utc = QDateTime::currentMSecsSinceEpoch();
            QStringList channels;
            for (uint32_t channel = 0; channel < 4; ++channel) {
                if (channel == 0 && !preciseAnglesReady) {
                    channels << (quickRMask ? QStringLiteral("通道 0（角度）：正在进行 R 快速校准。")
                                            : QStringLiteral("通道 0（角度）：等待角度校准。"));
                    continue;
                }
                const uint32_t needed = hex_partner_encode_legacy_udp(partner, channel, utc,
                    udpPayload.data(), udpBufferSize);
                if (needed && needed <= udpBufferSize) {
                    channels << QStringLiteral("通道 %1：%2").arg(channel)
                        .arg(QString::fromUtf8(udpPayload.constData(), int(needed - 1)));
                } else {
                    channels << QStringLiteral("通道 %1：协议数据编码失败。").arg(channel);
                }
            }
            udpText->setPlainText(channels.join("\n\n"));
        }
        QStringList angle_lines;
        for (int hand = 0; hand < 2; ++hand) {
            auto& p = canvas->pose[hand];
            const uint32_t bit = 1u << hand;
            const bool streaming = (current.streaming_hand_mask & bit) != 0;
            HexMocapHandDriverState driver{};
            driver.struct_size = sizeof(driver);
            hex_mocap_get_hand_driver_state(mocap, hand, &driver);
            const bool hasBaseline = (driver.flags & HEX_MOCAP_HAND_HAS_R) != 0;
            if (streaming != canvas->streaming[hand] || hasBaseline != canvas->hasBaseline[hand]) {
                canvas->streaming[hand] = streaming;
                canvas->hasBaseline[hand] = hasBaseline;
                canvasDirty = true;
            }
            if (usesUnityDefaults && !quickRMask && !sevenActive && (current.fresh_hand_mask & bit) &&
                (driver.layout == 7 || driver.layout == 11) && driver.layout != inputLayouts[hand] &&
#ifdef Q_OS_WIN
                hex_qt_fbx_set_input_layout(mocap, hand, driver.layout)) {
#else
                applyUnityInputLayout(mocap, hand, driver.layout)) {
#endif
                inputLayouts[hand] = driver.layout;
                canvas->hasBaseline[hand] = false;
                canvas->viewBasisValid[hand] = false;
                p = {};
                angles.reset(hand);
                canvasDirty = true;
                notify(QStringLiteral("%1已切换到 Unity M%2 源骨架，请重新进行 R 快速校准。")
                    .arg(handNames(bit)).arg(driver.layout));
            }
            if (canvas->hasBaseline[hand] && (current.fresh_hand_mask & bit)) {
                HexMocapDisplayPose fresh{}; fresh.struct_size = sizeof(fresh);
                if (hex_mocap_get_display_pose(mocap, hand, &fresh)) {
                    p = fresh;
                    canvasDirty = true;
                }
            }
            if (canvasDirty) canvas->captureViewBasis(hand);
            // 导出仍按 SDK 新帧进行，界面只格式化当前显示的角度。
            if (!streaming || !canvas->hasBaseline[hand] || !angles.calibrated[hand])
                angleSampleReady[hand] = false;
            if (canvas->hasBaseline[hand] && !(quickRMask & bit) && angles.update(hand, p))
                angleSampleReady[hand] = true;
            if (refreshAngles && streaming && !(quickRMask & bit) && angleSampleReady[hand]) {
                const auto& f = angles.state[hand].flexion;
                angle_lines << QString("%1 · 时间 %2 毫秒\n拇指：掌指关节 %3°，指间关节 %4°\n食指：%5° / %6° / %7°　中指：%8° / %9° / %10°\n无名指：%11° / %12° / %13°　小指：%14° / %15° / %16°")
                    .arg(hand ? "右手" : "左手").arg(angles.last_timestamp[hand])
                    .arg(f[2], 0, 'f', 1).arg(f[3], 0, 'f', 1)
                    .arg(f[5], 0, 'f', 1).arg(f[6], 0, 'f', 1).arg(f[7], 0, 'f', 1)
                    .arg(f[9], 0, 'f', 1).arg(f[10], 0, 'f', 1).arg(f[11], 0, 'f', 1)
                    .arg(f[13], 0, 'f', 1).arg(f[14], 0, 'f', 1).arg(f[15], 0, 'f', 1)
                    .arg(f[17], 0, 'f', 1).arg(f[18], 0, 'f', 1).arg(f[19], 0, 'f', 1);
                HexAnglesSnapshot precise{};
                precise.struct_size = sizeof(precise);
                if (hex_mocap_get_precise_angles(mocap, hand, &precise) && precise.calibrated)
                    // 精确角时间戳来自快照；拇指 CMC 使用 Hub 槽 1。
                    angle_lines << QString("%1精确角 · 时间 %2 毫秒：拇指掌指关节 %3°，食指掌指关节 %4°")
                        .arg(hand ? "右手" : "左手").arg(precise.timestamp_ms)
                        .arg(precise.finger[0][0], 0, 'f', 1).arg(precise.finger[1][0], 0, 'f', 1);
            }
        }
        if (refreshAngles) {
            if (!angle_lines.isEmpty()) {
                const auto angleDisplay = angle_lines.join("\n");
                if (angle_text->toPlainText() != angleDisplay) angle_text->setPlainText(angleDisplay);
                showingAngleSamples = true;
            } else if (showingAngleSamples) {
                angle_text->setPlainText(angleInstructions);
                showingAngleSamples = false;
            }
        }
        if (!refreshText) return;
        updateConnectionControls(current);
        streamButton->setText(current.stream_requested?QStringLiteral("暂停数据流"):QStringLiteral("恢复数据流"));
        HexGloveDeviceSnapshot d{};
        hex_glove_get_device_snapshot(glove, &d);
        HexPartnerTiming timing{};
        timing.struct_size = sizeof(timing);
        hex_partner_get_timing(partner, &timing);
        const uint32_t statusError = current.operation_error ? current.operation_error : current.last_error;
        QString connectionText = current.phase == HEX_PARTNER_STOPPED
            ? QStringLiteral("未连接") : activeConnection.description();
        if (current.phase != HEX_PARTNER_STOPPED && !activeConnection.wired) {
            char receiverId[7]{};
            const QString id = hex_glove_get_device_id(glove, receiverId, sizeof(receiverId))
                ? QString::fromLatin1(receiverId) : QStringLiteral("等待设备回复");
            connectionText += QStringLiteral("　｜　接收器设备 ID：%1").arg(id);
        }
        const auto statusText = QStringLiteral("%1　｜　%2　｜　输出：%3　｜　新帧：%4\n"
            "左手：%5 帧/秒 · 电量 %6%　　右手：%7 帧/秒 · 电量 %8%　　双手到达间隔：%9 毫秒\n"
            "操作 %10：%11　｜　错误：%12　｜　串口阶段/系统码：%13/%14　｜　腕部：%15")
            .arg(connectionText).arg(phaseName(current.phase))
            .arg(handNames(current.streaming_hand_mask)).arg(handNames(current.fresh_hand_mask))
            .arg(timing.observed_hz[0], 0, 'f', 1).arg(d.batt_left, 0, 'f', 0)
            .arg(timing.observed_hz[1], 0, 'f', 1).arg(d.batt_right, 0, 'f', 0)
            .arg(timing.hand_arrival_gap_ms).arg(current.operation_sequence)
            .arg(operationName(current.operation_state)).arg(errorName(statusError))
            .arg(current.port_error_stage).arg(current.platform_error_code)
            .arg(canvas->wristXyEnabled?QStringLiteral("XY 开启"):QStringLiteral("XY 锁定"));
        if (status->text() != statusText) status->setText(statusText);
    });
    if ((initialConnection.wired || !initialConnection.receiver.isEmpty()) && !startConnection(initialConnection))
        return 5;
    HexPartnerStatus initialStatus{};
    initialStatus.struct_size = sizeof(initialStatus);
    if (partner) hex_partner_get_status(partner, &initialStatus);
    updateConnectionControls(initialStatus);
    if (!partner) status->setText(QStringLiteral("请选择连接方式和串口，然后点击「连接手套」。"));
    // observed_hz 按本应用实际取得的新帧计算；33 ms 轮询会人为限制到约 30 Hz。
    timer.setTimerType(Qt::PreciseTimer);
    timer.start(5);
    renderTimer.setTimerType(Qt::PreciseTimer);
    renderTimer.start(renderIntervalMs);
    redrawViews();
    canvasDirty = false;
    window.setWindowTitle("HexacercleGlove");
    window.show();
    const int result = app.exec();
    // 先停止更新，再断开设备连接。
    renderTimer.stop();
    timer.stop();
    if (quickRMask) hex_mocap_cancel_r(mocap);
    if (partner) hex_partner_disconnect(partner);
    return result;
}
