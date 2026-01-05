#pragma once
#include <numeric>
#include <numbers>
#include <cmath>
#include <algorithm>

namespace mkp::trigo {

    template<typename T>
    consteval T degrees_to_radians_factor() {
        return std::numbers::pi_v<T> / T(180.);
    }

    template<typename T>
    consteval T radians_to_degrees_factor() {
        return T(180.) / std::numbers::pi_v<T>;
    }

    template<typename T, typename Tag>
        requires(std::floating_point<T>)
    class angle_unit {
    public:
        using underlying_type = T;
        using value_type = angle_unit<T, Tag>;
        using reference = value_type&;

        explicit constexpr angle_unit(T val = {}) noexcept : val_(val) {}

        [[nodiscard]] constexpr T value() const noexcept { return val_; }

        [[nodiscard]] friend constexpr bool operator==(value_type a, value_type b) noexcept {
            return a.value() == b.value();
        }

        [[nodiscard]] friend constexpr bool operator!=(value_type a, value_type b) noexcept {
            return a.value() != b.value();
        }

        [[nodiscard]] constexpr value_type operator-() const noexcept {
            return value_type(-val_);
        }

        [[nodiscard]] constexpr value_type operator+() const noexcept {
            return *this;
        }

        constexpr reference operator+=(value_type a) noexcept {
            val_ += a.val_;
            return *this;
        }

        constexpr reference operator-=(value_type a) noexcept {
            val_ -= a.val_;
            return *this;
        }

        constexpr reference operator*=(T t) noexcept {
            val_ *= t;
            return *this;
        }

        constexpr reference operator/=(T t) noexcept {
            val_ /= t;
            return *this;
        }

        [[nodiscard]] friend constexpr value_type operator+(value_type a, value_type b) noexcept {
            return value_type(a.val_ + b.val_);
        }

        [[nodiscard]] friend constexpr value_type operator-(value_type a, value_type b) noexcept {
            return value_type(a.val_ - b.val_);
        }

        [[nodiscard]] friend constexpr value_type operator*(value_type a, T t) noexcept {
            return value_type(a.val_ * t);
        }

        [[nodiscard]] friend constexpr value_type operator*(T t, value_type a) noexcept {
            return value_type(t * a.val_);
        }

        [[nodiscard]] friend constexpr value_type operator/(value_type a, T t) noexcept {
            return value_type(a.val_ / t);
        }
    private:
        T val_;
    };

    template<typename T>
    struct is_angle_unit : std::false_type {};

    template<typename T, typename Tag>
    struct is_angle_unit<angle_unit<T, Tag>> : std::true_type {};

    template<typename T>
    static constexpr bool is_angle_unit_v = is_angle_unit<T>::value;

    template<typename T>
    concept AngleUnit = is_angle_unit_v<T>;

    template<AngleUnit T>
    using angle_underlying_t = typename T::underlying_type;

    template<typename T>
    using degrees = angle_unit<T, struct degrees_tag>;
    using degrees_f = degrees<float>;
    using degrees_d = degrees<double>;

    template<typename T>
    using radians = angle_unit<T, struct radians_tag>;
    using radians_f = radians<float>;
    using radians_d = radians<double>;

    template<typename>
    inline constexpr bool always_false_v = false;

    template<AngleUnit T, AngleUnit U>
    struct angle_caster {
        constexpr T operator()(U u) {
            //If this static assert compiles it means you are using a conversion that is not implemented, see below
            static_assert(always_false_v<T>, "implement conversion from U to T");
        }
    };

    template<AngleUnit T>
    struct angle_caster<T, T> {
        constexpr T operator()(T t) {
            return t;
        }
    };

    template<typename T>
        requires(std::floating_point<T>)
    struct angle_caster<radians<T>, degrees<T>> {
        constexpr radians<T> operator()(degrees<T> u) {
            return radians<T>(u.value() * degrees_to_radians_factor<T>());
        }
    };

    template<typename T>
        requires(std::floating_point<T>)
    struct angle_caster<degrees<T>, radians<T>> {
        constexpr degrees<T> operator()(radians<T> u) {
            return degrees<T>(u.value() * radians_to_degrees_factor<T>());
        }
    };

    //Define conversion cast
    //Choice here is to define peer to peer conversions instead of doing it via a reference unit (rad for example)
    //It allows optimizations
    template<AngleUnit T, AngleUnit U>
    requires(std::is_same_v<angle_underlying_t<T>, angle_underlying_t<U>>)
    [[nodiscard]] constexpr T angle_cast(U u) noexcept {
        return angle_caster<T, U>{}(u);
    }

    //Constants
    template<AngleUnit T>
    static constexpr T period_v = angle_cast<T>(degrees<angle_underlying_t<T>>(angle_underlying_t<T>(360.)));

    template<AngleUnit T>
    static constexpr T demi_period_v = angle_cast<T>(degrees<angle_underlying_t<T>>(angle_underlying_t<T>(180.)));

    template<AngleUnit T>
    static constexpr T zero_v = angle_cast<T>(degrees<angle_underlying_t<T>>(angle_underlying_t<T>(0.)));

    //Functions

    template<AngleUnit T>
    [[nodiscard]] constexpr T fabs(T angle) noexcept {
        return T(std::fabs(angle.value()));
    }

    template<typename T, typename Tag, typename U>
    [[nodiscard]] constexpr T pow(angle_unit<T, Tag> angle, U exp) noexcept {
        return std::pow(angle.value(), exp);
    }

    template<AngleUnit T>
    [[nodiscard]] constexpr T fmod(T angle, T div) noexcept {
        return T(std::fmod(angle.value(), div.value()));
    }

    ///
    /// \brief positive_fmod Retrieve the positive remainder between zero angle and perimeter angle
    /// \param angle The angle to divide
    /// \param div The divisor
    /// \return The positive rest between 0° and 360° if degrees 0 and pi if radians
    ///
    template<AngleUnit T>
    [[nodiscard]] constexpr T positive_fmod(T angle, T div) noexcept {

        static constexpr auto to_positive = [](auto angle){
            if(angle.value() < zero_v<T>.value())
                return angle + period_v<T>;
            return angle;
        };

        return to_positive(fmod(angle, div));
    }

    /// <summary>
    /// Returns the distance between angle a and b in the same unit
    /// </summary>
    /// <typeparam name="T">Angle unit</typeparam>
    /// <param name="a">first angle</param>
    /// <param name="b">second angle</param>
    /// <returns>The positive distance d between a and b. d >= 0, d < period / 2 in T unit</returns>
    template<AngleUnit T>
    [[nodiscard]] constexpr T distance(T a, T b) noexcept {

        auto const theta1 = positive_fmod(a, period_v<T>);
        auto const theta2 = positive_fmod(b, period_v<T>);

        auto const diff = fabs(theta2-theta1);

        if(diff.value() <= demi_period_v<T>.value())
            return diff;

        return period_v<T> - diff;
    }

    ///
    /// \brief sdistance Returns the signed circular distance between two angles with trigonometric orientation
    /// e.g.
    /// - sdistance(0._degf, 270._degf) == -90._degf
    /// - sdistance(270._degf, 0._degf) == 90._degf
    /// \param a "From" angle
    /// \param b "To" angle
    /// \return The signed circular distance between a and b (between -180° and 180° if degrees and -pi and pi if radians)
    ///
    template<AngleUnit T>
    [[nodiscard]] constexpr T sdistance(T a, T b) noexcept {

        auto const theta1 = positive_fmod(a, period_v<T>);
        auto const theta2 = positive_fmod(b, period_v<T>);

        auto const diff = theta2-theta1;

        if(fabs(diff).value() <= demi_period_v<T>.value())
            return diff;

        if(diff.value() < zero_v<T>.value())
            return diff + period_v<T>;
        else
            return diff - period_v<T>;
    }

    ///
    /// \brief midpoint Returns the circular midpoint of two angles a and b between 0 and period_v
    /// if a and b are diametrically opposite then it is equivalent to std::midpoint mod period_v
    /// else it is defined as the midpoint of the smallest angle defined by a and b
    /// \param a The first angle
    /// \param b The second angle
    /// \return The circular midpoint between a and b
    template<AngleUnit T>
    [[nodiscard]] constexpr T midpoint(T a, T b) noexcept {
        auto const theta1 = positive_fmod(a, period_v<T>).value();
        auto const theta2 = positive_fmod(b, period_v<T>).value();

        auto [inf, sup] = std::minmax(theta1, theta2);

        auto sup_reevaluated = sup;

        auto const diff = sup_reevaluated - inf;

        if(diff > demi_period_v<T>.value())
            sup_reevaluated -= period_v<T>.value();

        auto m = std::midpoint(inf, sup_reevaluated);

        if(m < 0)
            m += period_v<T>.value();

        return T(m);
    }

    template<typename T, typename Tag>
    [[nodiscard]] constexpr T sin(angle_unit<T, Tag> angle) noexcept {
        return std::sin(angle_cast<radians<T>>(angle).value());
    }

    template<typename T, typename Tag>
    [[nodiscard]] constexpr T cos(angle_unit<T, Tag> angle) noexcept {
        return std::cos(angle_cast<radians<T>>(angle).value());
    }

    template<typename T, typename Tag>
    [[nodiscard]] constexpr T tan(angle_unit<T, Tag> angle) noexcept {
        return std::tan(angle_cast<radians<T>>(angle).value());
    }

    template<typename T>
    [[nodiscard]] constexpr radians<T> asin(T x) noexcept {
        return radians<T>(std::asin(x));
    }

    template<typename T>
    [[nodiscard]] constexpr radians<T> acos(T x) noexcept {
        return radians<T>(std::acos(x));
    }

    template<typename T>
    [[nodiscard]] constexpr radians<T> atan(T x) noexcept {
        return radians<T>(std::atan(x));
    }

    template<typename T>
    [[nodiscard]] constexpr radians<T> atan2(T y, T x) noexcept {
        return radians<T>(std::atan2(y, x));
    }

    enum class belonging {
        IN,
        OUT,
        UNDECIDABLE
    };

    template<AngleUnit T, AngleUnit U>
    struct strictly_less_bound_expression {
        T inf_;
        U val_;
    };

    template<typename T>
    struct is_strictly_less_bound_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_strictly_less_bound_expression_v = is_strictly_less_bound_expression<T>::value;

    template<AngleUnit T, AngleUnit U>
    struct is_strictly_less_bound_expression<strictly_less_bound_expression<T, U>> : std::true_type {};

    template<typename T>
    concept StrictlyLessBoundExpression = is_strictly_less_bound_expression_v<T>;

    // -------------------------------------------------------------------

    template<AngleUnit T, AngleUnit U>
    struct less_eq_bound_expression {
        T inf_;
        U val_;
    };

    template<typename T>
    struct is_less_eq_bound_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_less_eq_bound_expression_v = is_less_eq_bound_expression<T>::value;

    template<AngleUnit T, AngleUnit U>
    struct is_less_eq_bound_expression<less_eq_bound_expression<T, U>> : std::true_type {};

    template<typename T>
    concept LessEqBoundExpression = is_less_eq_bound_expression_v<T>;

    // -------------------------------------------------------------------

    template<StrictlyLessBoundExpression T, AngleUnit U>
    struct between_open_open_expression {
        T expr_;
        U sup_;

        [[nodiscard]] constexpr operator belonging() const noexcept {

            using angle_cast_type = U;

            static constexpr auto remainder = [](AngleUnit auto angle){ return positive_fmod(angle_cast<angle_cast_type>(angle), period_v<angle_cast_type>);};

            auto const a = remainder(expr_.inf_).value();
            auto b = remainder(expr_.val_).value();
            auto const c = remainder(sup_).value();

            auto [inf, sup] = std::minmax(a, c);

            auto const diff = sup - inf;

            if(diff == demi_period_v<angle_cast_type>.value()) {
                return b == inf || b == sup ? belonging::OUT : belonging::UNDECIDABLE;
            }

            bool in = inf < b && b < sup;

            if(diff < demi_period_v<angle_cast_type>.value())
                return in ? belonging::IN : belonging::OUT;

            return in ? belonging::OUT : belonging::IN;
        }

        [[nodiscard]] constexpr bool operator==(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) == belong;
        }

        [[nodiscard]] constexpr bool operator!=(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) != belong;
        }
    };

    template<typename T>
    struct is_between_open_open_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_between_open_open_expression_v = is_between_open_open_expression<T>::value;

    template<StrictlyLessBoundExpression T, AngleUnit U>
    struct is_between_open_open_expression<between_open_open_expression<T, U>> : std::true_type {};

    template<typename T>
    concept BetweenOpenOpenExpression = is_between_open_open_expression_v<T>;

    // -------------------------------------------------------------------

    template<LessEqBoundExpression T, AngleUnit U>
    struct between_close_open_expression {
        T expr_;
        U sup_;

        [[nodiscard]] constexpr operator belonging() const noexcept {

            using angle_cast_type = U;

            static constexpr auto remainder = [](AngleUnit auto angle){ return positive_fmod(angle_cast<angle_cast_type>(angle), period_v<angle_cast_type>);};

            auto const a = remainder(expr_.inf_).value();
            auto const b = remainder(expr_.val_).value();
            auto const c = remainder(sup_).value();

            auto const [inf, sup] = std::minmax(a, c);

            bool reversed = inf == c;

            bool in = reversed ? c < b && b <= a : a <= b && b < c;

            auto const diff = sup - inf;

            if(diff < demi_period_v<angle_cast_type>.value())
                return in ? belonging::IN : belonging::OUT;
            else if(diff > demi_period_v<angle_cast_type>.value())
                return in ? belonging::OUT : belonging::IN;

            if(b == a)
                return belonging::IN;
            if(b == c)
                return belonging::OUT;
            return belonging::UNDECIDABLE;
        }

        [[nodiscard]] constexpr bool operator==(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) == belong;
        }

        [[nodiscard]] constexpr bool operator!=(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) != belong;
        }
    };

    template<typename T>
    struct is_between_close_open_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_between_close_open_expression_v = is_between_close_open_expression<T>::value;

    template<LessEqBoundExpression T, AngleUnit U>
    struct is_between_close_open_expression<between_close_open_expression<T, U>> : std::true_type {};

    template<typename T>
    concept BetweenCloseOpenExpression = is_between_close_open_expression_v<T>;

    // -------------------------------------------------------------------

    template<StrictlyLessBoundExpression T, AngleUnit U>
    struct between_open_close_expression {
        T expr_;
        U sup_;

        [[nodiscard]] constexpr operator belonging() const noexcept {

            using angle_cast_type = U;

            static constexpr auto remainder = [](AngleUnit auto angle){ return positive_fmod(angle_cast<angle_cast_type>(angle), period_v<angle_cast_type>);};

            auto const a = remainder(expr_.inf_).value();
            auto const b = remainder(expr_.val_).value();
            auto const c = remainder(sup_).value();

            auto const [inf, sup] = std::minmax(a, c);

            bool reversed = inf == c;

            bool in = reversed ? c <= b && b < a : a < b && b <= c;

            auto const diff = sup - inf;

            if(diff < demi_period_v<angle_cast_type>.value())
                return in ? belonging::IN : belonging::OUT;
            else if(diff > demi_period_v<angle_cast_type>.value())
                return in ? belonging::OUT : belonging::IN;

            if(b == a)
                return belonging::OUT;
            if(b == c)
                return belonging::IN;
            return belonging::UNDECIDABLE;
        }

        [[nodiscard]] constexpr bool operator==(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) == belong;
        }

        [[nodiscard]] constexpr bool operator!=(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) != belong;
        }
    };

    template<typename T>
    struct is_between_open_close_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_between_open_close_expression_v = is_between_open_close_expression<T>::value;

    template<StrictlyLessBoundExpression T, AngleUnit U>
    struct is_between_open_close_expression<between_open_close_expression<T, U>> : std::true_type {};

    template<typename T>
    concept BetweenOpenCloseExpression = is_between_open_close_expression_v<T>;

    // -------------------------------------------------------------------

    template<LessEqBoundExpression T, AngleUnit U>
    struct between_close_close_expression {
        T expr_;
        U sup_;

        [[nodiscard]] constexpr operator belonging() const noexcept {

            using angle_cast_type = U;

            static constexpr auto remainder = [](AngleUnit auto angle){ return positive_fmod(angle_cast<angle_cast_type>(angle), period_v<angle_cast_type>);};

            auto const a = remainder(expr_.inf_).value();
            auto const b = remainder(expr_.val_).value();
            auto const c = remainder(sup_).value();

            auto const [inf, sup] = std::minmax(a, c);

            auto const diff = sup - inf;

            bool in = inf <= b && b <= sup;

            if(diff < demi_period_v<angle_cast_type>.value())
                return in ? belonging::IN : belonging::OUT;
            else if(diff > demi_period_v<angle_cast_type>.value())
                return in ? belonging::OUT : belonging::IN;

            if(b == a || b == c)
                return belonging::IN;

            return belonging::UNDECIDABLE;

        }

        [[nodiscard]] constexpr bool operator==(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) == belong;
        }

        [[nodiscard]] constexpr bool operator!=(belonging const belong) const noexcept {
            return static_cast<belonging>(*this) != belong;
        }
    };

    template<typename T>
    struct is_between_close_close_expression : std::false_type {};

    template<typename T>
    static constexpr bool is_between_close_close_expression_v = is_between_close_close_expression<T>::value;

    template<LessEqBoundExpression T, AngleUnit U>
    struct is_between_close_close_expression<between_close_close_expression<T, U>> : std::true_type {};

    template<typename T>
    concept BetweenCloseCloseExpression = is_between_close_close_expression_v<T>;

    // -------------------------------------------------------------------

    template<AngleUnit T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<(T t, U u) -> decltype(auto) {
        return strictly_less_bound_expression(t, u);
    }

    template<AngleUnit T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<=(T t, U u) -> decltype(auto) {
        return less_eq_bound_expression(t, u);
    }

    template<StrictlyLessBoundExpression T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<(T t, U u) -> decltype(auto) {
        return between_open_open_expression(t, u);
    }

    template<StrictlyLessBoundExpression T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<=(T t, U u) -> decltype(auto) {
        return between_open_close_expression(t, u);
    }

    template<LessEqBoundExpression T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<(T t, U u) -> decltype(auto) {
        return between_close_open_expression(t, u);
    }

    template<LessEqBoundExpression T, AngleUnit U>
    [[nodiscard]] constexpr auto operator<=(T t, U u) -> decltype(auto) {
        return between_close_close_expression(t, u);
    }
}

//Std format support

#include <format>

template<typename T>
struct std::formatter<::mkp::trigo::radians<T>> : std::formatter<T>
{
    template <class FormatContext>
    auto format(::mkp::trigo::radians<T> angle, FormatContext& ctx) const
    {
        return std::format_to(ctx.out(), "{}rd", angle.value());
    }
};

template<typename T>
struct std::formatter<::mkp::trigo::degrees<T>> : std::formatter<T>
{
    template <class FormatContext>
    auto format(::mkp::trigo::degrees<T> angle, FormatContext& ctx) const
    {
        return std::format_to(ctx.out(), "{}°", angle.value());
    }
};

//Iostream support

#include <iostream>

namespace mkp::trigo {
    template<typename T, typename Tag>
    std::ostream& operator<<(std::ostream& os, angle_unit<T, Tag> angle) {
        os << std::format("{}", angle);
        return os;
    }
}

//Custom litterals
//Consider using namespace mkp::trigo_literals to use them

namespace mkp::trigo_literals {
    constexpr ::mkp::trigo::degrees_f operator""_degf(long double v) {
        return ::mkp::trigo::degrees_f(static_cast<float>(v));
    }

    constexpr ::mkp::trigo::degrees_d operator""_degd(long double v) {
        return ::mkp::trigo::degrees_d(v);
    }

    constexpr ::mkp::trigo::radians_f operator""_radf(long double v) {
        return ::mkp::trigo::radians_f(static_cast<float>(v));
    }

    constexpr ::mkp::trigo::radians_d operator""_radd(long double v) {
        return ::mkp::trigo::radians_d(v);
    }
}
