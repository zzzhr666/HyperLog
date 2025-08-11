#pragma once

#include <ratio>

namespace logger {
template<typename Rep,typename Ratio>
class Space;

template<typename ToSpace,typename Rep,typename Ratio>
constexpr ToSpace space_cast(Space<Rep,Ratio> s) {
    using dest_ratio = std::ratio_divide<Ratio,typename ToSpace::ratio>;
    using common_type = std::common_type_t<Rep,typename ToSpace::rep>;
    common_type total_count = s.count() * dest_ratio::num / dest_ratio::den;
    return ToSpace(static_cast<typename ToSpace::rep>(total_count));

}

template<typename Rep,typename Ratio = std::ratio<1>>
class Space {
public:
    using rep = Rep;
    using ratio = Ratio;

    constexpr Space() = default;

    explicit constexpr Space(Rep rep):count_(rep){}

    template<typename Rep1,typename Ratio1>
    constexpr explicit Space(Space<Rep1,Ratio1>const& other):Space(space_cast<Space>(other)){}

    template<typename Rep1,typename Ratio1>
    constexpr Space& operator=(Space<Rep1,Ratio1>const& other) {
        count_ = space_cast<Space>(other).count();
        return *this;
    }

    constexpr Rep count() const {
        return count_;
    }

    Space& operator+=(const Space& other) {
        count_ += other.count();
        return *this;
    }

    Space& operator-=(const Space& other) {
        count_ -= other.count();
        return *this;
    }

    Space& operator*= (const Rep& scalar) {
        count_*=scalar;
        return *this;
    }

    Space& operator/= (const Rep& scalar) {
        count_ /= scalar;
        return *this;
    }

    Space& operator%= (const Rep& scalar) {
        count_ %= scalar;
        return *this;
    }

    Space& operator++() {
        ++count_;
        return *this;
    }

    Space& operator--() {
        --count_;
        return *this;
    }

    Space operator++(int) {
        auto tmp = *this;
        ++count_;
        return tmp;
    }

    Space operator--(int) {
        auto tmp = *this;
        --count_;
        return tmp;
    }



private:
    Rep count_;
};


template<typename Ratio1,typename Ratio2>
struct SpaceLess {
    static constexpr bool value = Ratio1::num * Ratio2::den < Ratio1::den * Ratio2::num;
};

template<typename Rep1,typename Ratio1,typename Rep2,typename Ratio2>
struct higher_precision_space {
    using type = std::conditional_t<SpaceLess<Ratio1,Ratio2>::value,Space<Rep1,Ratio1>,Space<Rep2,Ratio2>>;
};

template<typename Rep1,typename Ratio1,typename Rep2,typename Ratio2>
constexpr auto operator+(Space<Rep1,Ratio1>s1,Space<Rep2,Ratio2>s2) {
    using ret_type = typename higher_precision_space<Rep1,Ratio1,Rep2,Ratio2>::type;
    return ret_type(space_cast<ret_type>(s1).count() + space_cast<ret_type>(s2).count());
}

template<typename Rep1,typename Ratio1,typename Rep2,typename Ratio2>
constexpr auto operator-(Space<Rep1,Ratio1>s1,Space<Rep2,Ratio2>s2) {
    using ret_type = typename higher_precision_space<Rep1,Ratio1,Rep2,Ratio2>::type;
    return ret_type(space_cast<ret_type>(s1).count() - space_cast<ret_type>(s2).count());
}

using byte2bit = std::ratio<1,8>;
using kilo = std::ratio<1024L>;
using mega = std::ratio<1024L * 1024L>;
using giga = std::ratio<1024L * 1024L * 1024L>;
using tera = std::ratio<1024L * 1024L * 1024L * 1024LL>;

using Bits = Space<std::size_t,byte2bit>;
using Bytes = Space<std::size_t>;
using KiloBytes = Space<std::size_t,kilo>;
using MegaBytes = Space<std::size_t,mega>;
using GigaBytes = Space<std::size_t,giga>;
using TeraBytes = Space<std::size_t,tera>;

}
