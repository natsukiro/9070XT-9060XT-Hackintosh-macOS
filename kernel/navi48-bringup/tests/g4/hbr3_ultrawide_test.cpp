// Test hors matériel : la marge du mode 157 Hz de l'AW3423DWF sur un lien HBR3 x4.
// Compile : clang++ -std=c++17 -I../src/dcn tests/g4/hbr3_ultrawide_test.cpp
#include <cstdio>
#include "navi48_main_depth_pure.h"
#include "navi48_dp2_modes_pure.h"

// Timings relevés par edid-decode sur la surcharge Linux active.
constexpr uint32_t kPclk157 = 858250u;   // 3440x1440 @ 157.000 Hz, total 3520x1553
constexpr uint32_t kPclk100 = 538370u;   // CTA DTD4, 99.982 Hz, total 3566x1510
constexpr uint32_t kHbr2 = 540000u;
constexpr uint32_t kHbr3 = 810000u;

int main() {
    int bad = 0;
    auto check = [&](const char *what, bool ok) {
        std::printf("%-58s %s\n", what, ok ? "OK" : "ECHEC");
        if (!ok) ++bad;
    };

    // Capacité du lien à la profondeur réelle du stream (10 bpc).
    check("HBR2 x4 @10bpc porte 576000 kHz", n48maindepth::link_max_khz(kHbr2, 4u, 10u) == 576000u);
    check("HBR3 x4 @10bpc porte 864000 kHz", n48maindepth::link_max_khz(kHbr3, 4u, 10u) == 864000u);

    // Le mode 157 Hz ne tient PAS sur le lien entraîné aujourd'hui (HBR2).
    check("157 Hz refusé sur HBR2 x4 @10bpc", kPclk157 > n48maindepth::link_max_khz(kHbr2, 4u, 10u));
    // Et il tient sur HBR3, avec une marge faible mais réelle.
    check("157 Hz admis sur HBR3 x4 @10bpc", kPclk157 <= n48maindepth::link_max_khz(kHbr3, 4u, 10u));
    check("marge 157 Hz sur HBR3 < 2 %", (864000u - kPclk157) * 100u / 864000u < 2u);

    // Le mode CTA ~100 Hz tient déjà sur HBR2 : son filtrage n'est pas une question de débit.
    check("99.98 Hz admis sur HBR2 x4 @10bpc", kPclk100 <= n48maindepth::link_max_khz(kHbr2, 4u, 10u));

    // La règle du pilote compte 8/24 sans overhead 128b/132b : HBR2 x4 @8bpc = 720000 kHz.
    // 157 Hz (858250 kHz) ne tient donc sur HBR2 ni à 10 bpc ni à 8 bpc.
    check("HBR2 x4 @8bpc porte 720000 kHz", n48maindepth::link_max_khz(kHbr2, 4u, 8u) == 720000u);
    check("157 Hz refusé sur HBR2 x4 @8bpc", kPclk157 > n48maindepth::link_max_khz(kHbr2, 4u, 8u));

    std::printf("\n%s\n", bad ? "ECHECS" : "tout est bon");
    return bad != 0;
}
