#pragma once
#include <angles/angles.hpp>

#include <ranges>

#include <gtest/gtest.h>

using namespace mkp::trigo;
using namespace mkp::trigo_literals;

static constexpr double epsilon = 1E-5;

#define EXPECT_CLOSE(a, b) EXPECT_NEAR(a, b, epsilon)

template<typename T>
concept negable = requires(T t) {
    { -t };
};

template<typename T, typename U>
concept addable = requires(T t, U u) {
    { t + u };
};

template<typename T, typename U>
concept substractable = requires(T t, U u) {
    { t - u };
};

template<typename T, typename U>
concept multipliable = requires(T t, U u) {
    { t * u };
};

template<typename T, typename U>
concept dividable = requires(T t, U u) {
    { t * u };
};

template<typename T, typename U>
concept comparable = requires(T t, U u) {
    { t == u } -> std::convertible_to<bool>;
    {t != u } -> std::convertible_to<bool>;
};

template<typename T, typename U>
concept not_operable = !addable<T, U>
                       && !substractable<T, U>
                       && !multipliable<T, U>
                       && !dividable<T, U>
                       && !comparable<T, U>;

template<typename T>
concept operable = negable<T>
                   && addable<T, T>
                   && substractable<T, T>
                   && !multipliable<T, T>
                   && !dividable<T, T>
                   && multipliable<T, float>
                   && dividable<T, float>
                   && multipliable<T, double>
                   && dividable<T, double>
                   && comparable<T, T>;


template<typename T>
static constexpr auto pi_v = ::mkp::trigo::radians<T>(std::numbers::pi_v<T>);

static_assert(180._degf + 180._degf == 360._degf);
static_assert(180._degf - 180._degf == 0._degf);
static_assert(180._degf * 2 == 360._degf);
static_assert(180._degf / 2 == 90._degf);

static_assert(2._radf + 2._radf == 4._radf);
static_assert(2._radf - 2._radf == 0._radf);
static_assert(2._radf * 2 == 4._radf);
static_assert(2._radf / 2 == 1._radf);

static_assert(mkp::trigo::angle_cast<mkp::trigo::degrees_d>(pi_v<double>) == 180._degd);
static_assert(mkp::trigo::angle_cast<mkp::trigo::radians_d>(180._degd) == pi_v<double>);

static_assert(not_operable<mkp::trigo::degrees_f, mkp::trigo::radians_f>);
static_assert(not_operable<mkp::trigo::radians_f, mkp::trigo::degrees_f>);
static_assert(operable<mkp::trigo::degrees_f>);
static_assert(operable<mkp::trigo::radians_f>);

template<typename T>
auto linspace(T start, T end, std::size_t n) {
    return std::views::iota(std::size_t{0}, n)
           | std::views::transform([=](std::size_t i) {
                 return start + (end - start) * (i / double(n - 1));
             });
}

TEST(functions, sin)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const rads = linspace(0._radd, 4*pi_v<double>, N);
    auto const degs = linspace(0._degd, 720._degd, N);

    auto const zip = std::ranges::views::zip(rads, degs);
    for(auto const [r, d] : zip) {
        EXPECT_CLOSE(mkp::trigo::sin(d), mkp::trigo::sin(r));
    }
}

TEST(functions, cos)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const rads = linspace(0._radd, 4*pi_v<double>, N);
    auto const degs = linspace(0._degd, 720._degd, N);

    auto const zip = std::ranges::views::zip(rads, degs);
    for(auto const [r, d] : zip) {
        EXPECT_CLOSE(mkp::trigo::cos(d), mkp::trigo::cos(r));
    }
}

TEST(functions, tan)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const rads = linspace(0._radd, 4*pi_v<double>, N);
    auto const degs = linspace(0._degd, 720._degd, N);

    auto const zip = std::ranges::views::zip(rads, degs);
    for(auto const [r, d] : zip) {
        EXPECT_CLOSE(mkp::trigo::tan(d), mkp::trigo::tan(r));
    }
}

TEST(functions, asin_invariance)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const x_line = linspace(-1., 1., N);

    for(auto const x : x_line) {
        EXPECT_CLOSE(sin(asin(x)), x);
    }
}

TEST(functions, acos_invariance)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const x_line = linspace(-1., 1., N);

    for(auto const x : x_line) {
        EXPECT_CLOSE(cos(acos(x)), x);
    }
}

TEST(functions, atan_invariance)
{
    static constexpr auto N = 1000;
    static_assert(N > 1);
    auto const x_line = linspace(-100., 100., N);

    for(auto const x : x_line) {
        EXPECT_CLOSE(tan(atan(x)), x);
    }
}

TEST(functions, fabs)
{
    EXPECT_CLOSE(mkp::trigo::fabs(90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fabs(180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::fabs(270._degf).value(), 270.);
    EXPECT_CLOSE(mkp::trigo::fabs(360._degf).value(), 360.);

    EXPECT_CLOSE(mkp::trigo::fabs(-90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fabs(-180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::fabs(-270._degf).value(), 270.);
    EXPECT_CLOSE(mkp::trigo::fabs(-360._degf).value(), 360.);

    EXPECT_CLOSE(mkp::trigo::fabs(1*pi_v<double>/4).value(), (1 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(2*pi_v<double>/4).value(), (2 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(3*pi_v<double>/4).value(), (3 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(4*pi_v<double>/4).value(), (4 * pi_v<double> / 4).value());

    EXPECT_CLOSE(mkp::trigo::fabs(-1*pi_v<double>/4).value(), (1 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(-2*pi_v<double>/4).value(), (2 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(-3*pi_v<double>/4).value(), (3 * pi_v<double> / 4).value());
    EXPECT_CLOSE(mkp::trigo::fabs(-4*pi_v<double>/4).value(), (4 * pi_v<double> / 4).value());
}

TEST(functions, pow)
{
    EXPECT_CLOSE(mkp::trigo::pow(2._degf, 0), 1);
    EXPECT_CLOSE(mkp::trigo::pow(2._degf, 1), 2);
    EXPECT_CLOSE(mkp::trigo::pow(2._degf, 2), 4);
    EXPECT_CLOSE(mkp::trigo::pow(2._degf, 3), 8);

    EXPECT_CLOSE(mkp::trigo::pow(2._radf, 0), 1);
    EXPECT_CLOSE(mkp::trigo::pow(2._radf, 1), 2);
    EXPECT_CLOSE(mkp::trigo::pow(2._radf, 2), 4);
    EXPECT_CLOSE(mkp::trigo::pow(2._radf, 3), 8);
}

TEST(functions, fmod)
{
    EXPECT_CLOSE(mkp::trigo::fmod(0._degf, 360._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::fmod(90._degf, 360._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fmod(450._degf, 360._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fmod(810._degf, 360._degf).value(), 90.);


    EXPECT_CLOSE(mkp::trigo::fmod(-0._degf, 360._degf).value(), -0.);
    EXPECT_CLOSE(mkp::trigo::fmod(-90._degf, 360._degf).value(), -90.);
    EXPECT_CLOSE(mkp::trigo::fmod(-450._degf, 360._degf).value(), -90.);
    EXPECT_CLOSE(mkp::trigo::fmod(-810._degf, 360._degf).value(), -90.);

    EXPECT_CLOSE(mkp::trigo::fmod(0._degf, -360._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::fmod(90._degf, -360._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fmod(450._degf, -360._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::fmod(810._degf, -360._degf).value(), 90.);


    EXPECT_CLOSE(mkp::trigo::fmod(-0._degf, -360._degf).value(), -0.);
    EXPECT_CLOSE(mkp::trigo::fmod(-90._degf, -360._degf).value(), -90.);
    EXPECT_CLOSE(mkp::trigo::fmod(-450._degf, -360._degf).value(), -90.);
    EXPECT_CLOSE(mkp::trigo::fmod(-810._degf, -360._degf).value(), -90.);
}

TEST(functions, distance)
{
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, -0._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, -90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, -180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, -270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, -360._degf).value(), 0.);

    EXPECT_CLOSE(mkp::trigo::distance(0._degf, 0._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, 90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, 180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, 270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(0._degf, 360._degf).value(), 0.);

    EXPECT_CLOSE(mkp::trigo::distance(90._degf, -0._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, -90._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, -180._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, -270._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, -360._degf).value(), 90.);

    EXPECT_CLOSE(mkp::trigo::distance(90._degf, 0._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, 90._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, 180._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, 270._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(90._degf, 360._degf).value(), 90.);

    EXPECT_CLOSE(mkp::trigo::distance(180._degf, -0._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, -90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, -180._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, -270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, -360._degf).value(), 180.);

    EXPECT_CLOSE(mkp::trigo::distance(180._degf, 0._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, 90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, 180._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, 270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(180._degf, 360._degf).value(), 180.);

    EXPECT_CLOSE(mkp::trigo::distance(270._degf, -0._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, -90._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, -180._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, -270._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, -360._degf).value(), 90.);

    EXPECT_CLOSE(mkp::trigo::distance(270._degf, 0._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, 90._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, 180._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, 270._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(270._degf, 360._degf).value(), 90.);

    EXPECT_CLOSE(mkp::trigo::distance(360._degf, -0._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, -90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, -180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, -270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, -360._degf).value(), 0.);

    EXPECT_CLOSE(mkp::trigo::distance(360._degf, 0._degf).value(), 0.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, 90._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, 180._degf).value(), 180.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, 270._degf).value(), 90.);
    EXPECT_CLOSE(mkp::trigo::distance(360._degf, 360._degf).value(), 0.);

    //Radians test

    constexpr auto _0   = 0._radf;
    constexpr auto _90  = pi_v<float> * 0.5f;
    constexpr auto _180 = pi_v<float> * 1.0f;
    constexpr auto _270 = pi_v<float> * 1.5f;
    constexpr auto _360 = pi_v<float> * 2.0f;

    EXPECT_CLOSE(distance(_0, -_0).value(),    _0.value());
    EXPECT_CLOSE(distance(_0, -_90).value(),   _90.value());
    EXPECT_CLOSE(distance(_0, -_180).value(),  _180.value());
    EXPECT_CLOSE(distance(_0, -_270).value(),  _90.value());
    EXPECT_CLOSE(distance(_0, -_360).value(),  _0.value());

    EXPECT_CLOSE(distance(_0, _0).value(),     _0.value());
    EXPECT_CLOSE(distance(_0, _90).value(),    _90.value());
    EXPECT_CLOSE(distance(_0, _180).value(),   _180.value());
    EXPECT_CLOSE(distance(_0, _270).value(),   _90.value());
    EXPECT_CLOSE(distance(_0, _360).value(),   _0.value());

    EXPECT_CLOSE(distance(_90, -_0).value(),   _90.value());
    EXPECT_CLOSE(distance(_90, -_90).value(),  _180.value());
    EXPECT_CLOSE(distance(_90, -_180).value(), _90.value());
    EXPECT_CLOSE(distance(_90, -_270).value(), _0.value());
    EXPECT_CLOSE(distance(_90, -_360).value(), _90.value());

    EXPECT_CLOSE(distance(_90, _0).value(),    _90.value());
    EXPECT_CLOSE(distance(_90, _90).value(),   _0.value());
    EXPECT_CLOSE(distance(_90, _180).value(),  _90.value());
    EXPECT_CLOSE(distance(_90, _270).value(),  _180.value());
    EXPECT_CLOSE(distance(_90, _360).value(),  _90.value());

    EXPECT_CLOSE(distance(_180, -_0).value(),   _180.value());
    EXPECT_CLOSE(distance(_180, -_90).value(),  _90.value());
    EXPECT_CLOSE(distance(_180, -_180).value(), _0.value());
    EXPECT_CLOSE(distance(_180, -_270).value(), _90.value());
    EXPECT_CLOSE(distance(_180, -_360).value(), _180.value());

    EXPECT_CLOSE(distance(_180, _0).value(),    _180.value());
    EXPECT_CLOSE(distance(_180, _90).value(),   _90.value());
    EXPECT_CLOSE(distance(_180, _180).value(),  _0.value());
    EXPECT_CLOSE(distance(_180, _270).value(),  _90.value());
    EXPECT_CLOSE(distance(_180, _360).value(),  _180.value());

    EXPECT_CLOSE(distance(_270, -_0).value(),    _90.value());
    EXPECT_CLOSE(distance(_270, -_90).value(),   _0.value());
    EXPECT_CLOSE(distance(_270, -_180).value(),  _90.value());
    EXPECT_CLOSE(distance(_270, -_270).value(),  _180.value());
    EXPECT_CLOSE(distance(_270, -_360).value(),  _90.value());

    EXPECT_CLOSE(distance(_270, _0).value(),    _90.value());
    EXPECT_CLOSE(distance(_270, _90).value(),   _180.value());
    EXPECT_CLOSE(distance(_270, _180).value(),  _90.value());
    EXPECT_CLOSE(distance(_270, _270).value(),  _0.value());
    EXPECT_CLOSE(distance(_270, _360).value(),  _90.value());

    EXPECT_CLOSE(distance(_360, -_0).value(),    _0.value());
    EXPECT_CLOSE(distance(_360, -_90).value(),   _90.value());
    EXPECT_CLOSE(distance(_360, -_180).value(),  _180.value());
    EXPECT_CLOSE(distance(_360, -_270).value(),  _90.value());
    EXPECT_CLOSE(distance(_360, -_360).value(),  _0.value());

    EXPECT_CLOSE(distance(_360, _0).value(),     _0.value());
    EXPECT_CLOSE(distance(_360, _90).value(),    _90.value());
    EXPECT_CLOSE(distance(_360, _180).value(),   _180.value());
    EXPECT_CLOSE(distance(_360, _270).value(),   _90.value());
    EXPECT_CLOSE(distance(_360, _360).value(),   _0.value());
}

TEST(functions, midpoint_same_values) {
    EXPECT_CLOSE(midpoint(0._degf, 0._degf).value(), 0.);
    EXPECT_CLOSE(midpoint(90._degf, 90._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(180._degf, 180._degf).value(), 180.);
    EXPECT_CLOSE(midpoint(270._degf, 270._degf).value(), 270.);
    EXPECT_CLOSE(midpoint(360._degf, 360._degf).value(), 0.);


    EXPECT_CLOSE(midpoint(-90._degf, -90._degf).value(), 270.);
    EXPECT_CLOSE(midpoint(-180._degf, -180._degf).value(), 180.);
    EXPECT_CLOSE(midpoint(-270._degf, -270._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(-360._degf, -360._degf).value(), 0.);
}

TEST(functions, midpoint_classic) {
    EXPECT_CLOSE(midpoint(0._degf, 90._degf).value(), 45.);
    EXPECT_CLOSE(midpoint(90._degf, 180._degf).value(), 135.);
    EXPECT_CLOSE(midpoint(180._degf, 270._degf).value(), 225.);
    EXPECT_CLOSE(midpoint(270._degf, 360._degf).value(), 315.);
    EXPECT_CLOSE(midpoint(360._degf, 450._degf).value(), 45.);


    EXPECT_CLOSE(midpoint(-90._degf, -180._degf).value(), 225.);
    EXPECT_CLOSE(midpoint(-180._degf, -270._degf).value(), 135.);
    EXPECT_CLOSE(midpoint(-270._degf, -360._degf).value(), 45.);
    EXPECT_CLOSE(midpoint(-360._degf, -450._degf).value(), 315.);
}

TEST(functions, mid_point_critical) {
    EXPECT_CLOSE(midpoint(0._degf, 180._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(90._degf, 270._degf).value(), 180.);
    EXPECT_CLOSE(midpoint(180._degf, 0._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(270._degf, 90._degf).value(), 180.);

    EXPECT_CLOSE(midpoint(0._degf, -180._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(-90._degf, -270._degf).value(), 180.);
    EXPECT_CLOSE(midpoint(-180._degf, 0._degf).value(), 90.);
    EXPECT_CLOSE(midpoint(-270._degf, -90._degf).value(), 180.);
}

TEST(circular_angle, open_open_small) {
    EXPECT_TRUE(belonging::IN == (45._degf  < 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 450._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 450._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 450._degf < 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 810._degf < 495._degf));

    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -450._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -450._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -450._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  < 495._degf));
}

TEST(circular_angle, open_open_big) {
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 90._degf  < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 90._degf  < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 450._degf < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 90._degf  < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 90._degf  < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 450._degf < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 450._degf < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 450._degf < 405._degf));

    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 0._degf   < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 0._degf   < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 360._degf < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 0._degf   < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 0._degf   < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 360._degf < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 360._degf < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 360._degf < 405._degf));
}

TEST(circular_angle, open_open_critical) {
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 450._degf < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 450._degf < 495._degf));

    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -450._degf < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -450._degf < 495._degf));

    EXPECT_TRUE(belonging::OUT == (-45._degf  < -45._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -45._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -405._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -45._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -45._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -405._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -405._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -405._degf < 495._degf));

    EXPECT_TRUE(belonging::OUT == (-45._degf  < 135._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < 135._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < 495._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < 135._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < 135._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < 495._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < 495._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < 495._degf < 495._degf));
}

// ---------------------------------------------------------

TEST(circular_angle, open_close_small) {
    EXPECT_TRUE(belonging::IN == (45._degf  < 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf < 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 450._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  < 810._degf <= 495._degf));

    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf < -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -450._degf <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  < -90._degf  <= 495._degf));
}

TEST(circular_angle, open_close_big) {
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 90._degf  <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 90._degf  <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 450._degf <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 90._degf  <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 90._degf  <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 450._degf <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  < 450._degf <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf < 450._degf <= 405._degf));

    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 0._degf   <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 0._degf   <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 360._degf <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 0._degf   <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 0._degf   <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 360._degf <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  < 360._degf <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf < 360._degf <= 405._degf));
}

TEST(circular_angle, open_close_critical) {
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < 450._degf <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < 450._degf <= 495._degf));

    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  < -450._degf <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf < -450._degf <= 495._degf));

    EXPECT_TRUE(belonging::OUT == (-45._degf  < -45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -405._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -405._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  < -405._degf <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf < -405._degf <= 495._degf));

    EXPECT_TRUE(belonging::IN == (-45._degf  < 135._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  < 135._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  < 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf < 135._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf < 135._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf < 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  < 495._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf < 495._degf <= 495._degf));
}

// ---------------------------------------------------------

TEST(circular_angle, close_open_small) {
    EXPECT_TRUE(belonging::IN == (45._degf  <= 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 450._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 450._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 450._degf < 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 810._degf < 495._degf));

    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -450._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -450._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -450._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  < 495._degf));
}

TEST(circular_angle, close_open_big) {
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 90._degf  < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 90._degf  < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 450._degf < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 90._degf  < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 90._degf  < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 450._degf < 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 450._degf < 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 450._degf < 405._degf));

    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 0._degf   < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 0._degf   < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 360._degf < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 0._degf   < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 0._degf   < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 360._degf < 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 360._degf < 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 360._degf < 405._degf));
}

TEST(circular_angle, close_open_critical) {
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 450._degf < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 450._degf < 495._degf));

    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -90._degf  < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -90._degf  < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -450._degf < 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -450._degf < 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -450._degf < 495._degf));

    EXPECT_TRUE(belonging::IN == (-45._degf  <= -45._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -45._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -405._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -45._degf  < 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -45._degf  < 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -405._degf < 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -405._degf < 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -405._degf < 495._degf));

    EXPECT_TRUE(belonging::OUT == (-45._degf  <= 135._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  <= 135._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  <= 495._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf <= 135._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf <= 135._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf <= 495._degf < 135._degf));
    EXPECT_TRUE(belonging::OUT == (-45._degf  <= 495._degf < 495._degf));
    EXPECT_TRUE(belonging::OUT == (-405._degf <= 495._degf < 495._degf));
}

// ---------------------------------------------------------

TEST(circular_angle, close_close_small) {
    EXPECT_TRUE(belonging::IN == (45._degf  <= 45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 405._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 405._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 405._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf  <= 405._degf <= 495._degf));

    EXPECT_TRUE(belonging::IN == (45._degf  <= 135._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 135._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 135._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 135._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 495._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf  <= 495._degf <= 495._degf));

    EXPECT_TRUE(belonging::IN == (45._degf  <= 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf <= 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (45._degf  <= 450._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (405._degf  <= 450._degf <= 495._degf));

    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (405._degf <= -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -450._degf <= 495._degf));
    EXPECT_TRUE(belonging::OUT == (45._degf  <= -90._degf  <= 495._degf));
}

TEST(circular_angle, close_close_big) {
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 90._degf  <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 90._degf  <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 450._degf <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 90._degf  <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 90._degf  <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 450._degf <= 45._degf));
    EXPECT_TRUE(belonging::OUT ==  (-45._degf  <= 450._degf <= 405._degf));
    EXPECT_TRUE(belonging::OUT ==  (-405._degf <= 450._degf <= 405._degf));

    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 0._degf   <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 0._degf   <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 360._degf <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 0._degf   <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 0._degf   <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 360._degf <= 45._degf));
    EXPECT_TRUE(belonging::IN ==  (-45._degf  <= 360._degf <= 405._degf));
    EXPECT_TRUE(belonging::IN ==  (-405._degf <= 360._degf <= 405._degf));
}

TEST(circular_angle, close_close_critical) {
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= 450._degf <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= 450._degf <= 495._degf));

    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -90._degf  <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -90._degf  <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -450._degf <= 135._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf  <= -450._degf <= 495._degf));
    EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -450._degf <= 495._degf));

    EXPECT_TRUE(belonging::IN == (-45._degf  <= -45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -405._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -45._degf  <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -45._degf  <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -405._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= -405._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= -405._degf <= 495._degf));

    EXPECT_TRUE(belonging::IN == (-45._degf  <= 135._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= 135._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= 135._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= 135._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= 495._degf <= 135._degf));
    EXPECT_TRUE(belonging::IN == (-45._degf  <= 495._degf <= 495._degf));
    EXPECT_TRUE(belonging::IN == (-405._degf <= 495._degf <= 495._degf));
}
