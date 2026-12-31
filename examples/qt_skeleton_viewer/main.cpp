#include "hex_glove/hex_partner_api.h"
#include <QApplication>
#include <QElapsedTimer>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <algorithm>
#include <array>
#include <cmath>

class SkeletonView : public QWidget {
public:
    std::array<HexMocapDisplayPose, 2> poses{};
    std::array<HexMocapSkeletonDefinition, 2> skeletons{};
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.fillRect(rect(), Qt::white);
        p.setRenderHint(QPainter::Antialiasing);
        const qreal scale = std::min(width() * 2.0, height() * 2.8);
        for (int hand = 0; hand < 2; ++hand) {
            const auto& pose = poses[hand];
            if (!(pose.valid_mask & 1u)) continue;
            const auto& wrist = pose.world_position[0];
            auto point = [&](int i) {
                const auto& v = pose.world_position[i];
                return QPointF(width() * (hand ? 0.75 : 0.25) + scale * (v.x - wrist.x),
                    height() * 0.64 - scale * (v.y - wrist.y + 0.65 * (v.z - wrist.z)));
            };
            p.setPen(QPen(hand ? Qt::darkBlue : Qt::darkGreen, 3));
            for (int i = 1; i < 21; ++i) {
                int parent = skeletons[hand].parent[i];
                if (parent < 0 || parent >= 21) continue;
                unsigned required = (1u << i) | (1u << parent);
                if ((pose.valid_mask & required) == required) p.drawLine(point(parent), point(i));
            }
        }
    }
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    auto glove = hex_glove_create();
    auto mocap = glove ? hex_mocap_create(glove) : nullptr;
    HexPartnerConfig config{};
    config.struct_size = sizeof(config);
    auto partner = mocap && hex_partner_config_init(&config)
        ? hex_partner_create(glove, mocap, nullptr, &config) : nullptr;
    int result = 1;
    if (partner) {
        HexPartnerStatus status{};
        status.struct_size = sizeof(status);
        if (app.arguments().contains("--self-test")) {
            result = hex_partner_get_status(partner, &status) ? 0 : 1;
        } else {
            QWidget window;
            window.setWindowTitle("Hexacercle skeleton viewer");
            auto* layout = new QVBoxLayout(&window);
            auto* label = new QLabel(&window);
            auto* view = new SkeletonView;
            auto* connectButton = new QPushButton("Connect receiver", &window);
            layout->addWidget(label);
            layout->addWidget(view, 1);
            layout->addWidget(connectButton);
            QElapsedTimer clock;
            clock.start();
            QObject::connect(connectButton, &QPushButton::clicked, [&] {
                if (!hex_partner_get_status(partner, &status)) return;
                if (status.phase == HEX_PARTNER_STOPPED || status.phase == HEX_PARTNER_FAILED)
                    hex_partner_connect(partner, clock.elapsed());
                else
                    hex_partner_disconnect(partner);
            });
            QTimer timer;
            QObject::connect(&timer, &QTimer::timeout, [&] {
                const int updated = hex_partner_tick(partner, clock.elapsed());
                if (!hex_partner_get_status(partner, &status)) {
                    label->setText("Status unavailable");
                    view->poses = {};
                    view->update();
                    return;
                }
                if (!updated) status.fresh_hand_mask = 0;
                label->setText(QString("Phase %1    Error %2    Fresh hand mask %3")
                    .arg(status.phase).arg(status.last_error).arg(status.fresh_hand_mask));
                connectButton->setText(status.phase == HEX_PARTNER_STOPPED || status.phase == HEX_PARTNER_FAILED
                    ? "Connect receiver" : "Disconnect");
                for (int hand = 0; hand < 2; ++hand) {
                    auto& pose = view->poses[hand];
                    auto& skeleton = view->skeletons[hand];
                    pose.struct_size = sizeof(pose);
                    skeleton.struct_size = sizeof(skeleton);
                    if (!(status.fresh_hand_mask & (1u << hand)) ||
                        !hex_mocap_get_skeleton_definition(mocap, hand, &skeleton) ||
                        !hex_mocap_get_display_pose(mocap, hand, &pose)) pose.valid_mask = 0;
                    else pose.valid_mask &= pose.tracked_mask;
                }
                view->update();
            });
            window.resize(720, 400);
            timer.start(16);
            window.show();
            result = app.exec();
        }
        hex_partner_destroy(partner);
    }
    if (mocap) hex_mocap_destroy(mocap);
    if (glove) hex_glove_destroy(glove);
    return result;
}
