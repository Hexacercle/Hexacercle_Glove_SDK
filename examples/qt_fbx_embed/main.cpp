#include "hex_glove/hex_qt_fbx_view.h"
#include "../sample_session.h"
#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

// Additional widget entries in the bundled HexQtFbxView.dll.
extern "C" __declspec(dllimport) QWidget* hex_qt_fbx_create(QWidget* parent);
extern "C" __declspec(dllimport) int hex_qt_fbx_set_pose(
    QWidget* view, int hand, const HexMocapDisplayPose* pose);

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    SampleOptions options;
    if (!parseOptions(argc, argv, options)) {
        usage(argv[0]);
        return 2;
    }
    SampleSession sdk;
    if (!sdk.initialize() || !hex_qt_fbx_configure_default_model(sdk.mocap) || !sdk.configure(options)) return 1;
    QWidget window;
    auto* layout = new QVBoxLayout(&window);
    auto* view = hex_qt_fbx_create(&window);
    if (!view) return 1;
    layout->addWidget(view, 1);
    for (int hand = 0; hand < 2; ++hand) {
        HexMocapDisplayPose standby{};
        standby.struct_size = sizeof(standby);
        if (!hex_qt_fbx_get_idle_pose(hand, &standby) || !hex_qt_fbx_set_pose(view, hand, &standby)) return 1;
    }
    if (options.selfTest) return 0;
    auto* label = new QLabel(&window);
    auto* button = new QPushButton("Connect", &window);
    layout->addWidget(label);
    layout->addWidget(button);
    window.setWindowTitle("Hexacercle FBX widget example");
    window.resize(960, 600);
    auto clock = std::chrono::steady_clock::now();
    HexPartnerStatus status{};
    status.struct_size = sizeof(status);
    QObject::connect(button, &QPushButton::clicked, [&] {
        if (!hex_partner_get_status(sdk.partner, &status)) return;
        if (status.phase == HEX_PARTNER_STOPPED || status.phase == HEX_PARTNER_FAILED)
            hex_partner_connect(sdk.partner, SampleSession::elapsedMs(clock));
        else hex_partner_disconnect(sdk.partner);
    });
    int sourceLayout[2] = {11, 11};
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        const int updated = hex_partner_tick(sdk.partner, SampleSession::elapsedMs(clock));
        if (!hex_partner_get_status(sdk.partner, &status)) {
            label->setText("Status unavailable");
            for (int hand = 0; hand < 2; ++hand) hex_qt_fbx_set_pose(view, hand, nullptr);
            return;
        }
        if (!updated) status.fresh_hand_mask = 0;
        label->setText(QString("Phase %1  Error %2  Fresh hands %3")
            .arg(status.phase).arg(status.last_error).arg(status.fresh_hand_mask));
        button->setText(status.phase == HEX_PARTNER_STOPPED || status.phase == HEX_PARTNER_FAILED
            ? "Connect" : "Disconnect");
        for (int hand = 0; hand < 2; ++hand) {
            HexMocapHandDriverState driver{};
            driver.struct_size = sizeof(driver);
            if ((status.fresh_hand_mask & (1u << hand)) &&
                hex_mocap_get_hand_driver_state(sdk.mocap, hand, &driver) &&
                (driver.layout == 7 || driver.layout == 11) && driver.layout != sourceLayout[hand] &&
                hex_qt_fbx_set_input_layout(sdk.mocap, hand, driver.layout)) {
                sourceLayout[hand] = driver.layout;
            }
            HexMocapDisplayPose pose{};
            pose.struct_size = sizeof(pose);
            if ((status.fresh_hand_mask & (1u << hand)) &&
                hex_mocap_get_display_pose(sdk.mocap, hand, &pose) &&
                pose.valid_mask == 0x1fffff && pose.tracked_mask) hex_qt_fbx_set_pose(view, hand, &pose);
            else hex_qt_fbx_set_pose(view, hand, nullptr);
        }
    });
    timer.start(16);
    window.show();
    return app.exec();
}
