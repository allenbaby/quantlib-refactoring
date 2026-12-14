#ifndef CSC582_QUANTLIB_PATH_PRICER_TEST_STUB_HPP
#define CSC582_QUANTLIB_PATH_PRICER_TEST_STUB_HPP

#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace QuantLib {

using Real = double;
using DiscountFactor = double;
using Time = double;
using Size = std::size_t;
using TimeGrid = std::vector<Time>;

template <class T>
T Null() {
    return std::numeric_limits<T>::max();
}

namespace ext {
template <class T>
using shared_ptr = std::shared_ptr<T>;
}

struct DoubleBarrier {
    enum Type { KnockIn, KnockOut };
};

struct Option {
    enum Type { Put = -1, Call = 1 };
};

class StochasticProcess1D {};

struct PseudoRandom {
    struct urng_type {
        explicit urng_type(unsigned long seed) : seed(seed) {}
        unsigned long seed;
    };

    class ursg_type {
      public:
        struct sample_type {
            std::vector<Real> value;
        };

        ursg_type(Size dimension, const urng_type&)
        : dimension_(dimension) {}

        sample_type nextSequence() const {
            return sample_type{std::vector<Real>(dimension_, 0.5)};
        }

      private:
        Size dimension_;
    };
};

class Path {
  public:
    Path(std::vector<Time> times, std::vector<Real> values)
    : times_(std::move(times)), values_(std::move(values)) {
        if (times_.size() != values_.size())
            throw std::invalid_argument("times and values must have equal length");
    }

    Size length() const { return values_.size(); }
    Real front() const { return values_.front(); }
    Real back() const { return values_.back(); }
    Real operator[](Size index) const { return values_.at(index); }
    TimeGrid timeGrid() const { return times_; }

  private:
    std::vector<Time> times_;
    std::vector<Real> values_;
};

template <class T>
class PathPricer {
  public:
    virtual ~PathPricer() = default;
    virtual Real operator()(const T&) const = 0;
};

class PlainVanillaPayoff {
  public:
    PlainVanillaPayoff(Option::Type type, Real strike)
    : type_(type), strike_(strike) {}

    Real operator()(Real price) const {
        return type_ == Option::Call ? std::max(price - strike_, 0.0)
                                     : std::max(strike_ - price, 0.0);
    }

  private:
    Option::Type type_;
    Real strike_;
};

class DoubleBarrierPathPricer : public PathPricer<Path> {
  public:
    DoubleBarrierPathPricer(
        DoubleBarrier::Type barrierType,
        Real barrierLow,
        Real barrierHigh,
        Real rebate,
        Option::Type type,
        Real strike,
        const std::vector<DiscountFactor>& discounts);

    // Test-only adapter that lets the unchanged baseline characterization
    // fixture call the upstream implementation's narrower constructor.
    DoubleBarrierPathPricer(
        DoubleBarrier::Type barrierType,
        Real barrierLow,
        Real barrierHigh,
        Real rebate,
        Option::Type type,
        Real strike,
        const std::vector<DiscountFactor>& discounts,
        const ext::shared_ptr<StochasticProcess1D>& diffProcess,
        const PseudoRandom::ursg_type& sequenceGen)
    : DoubleBarrierPathPricer(barrierType, barrierLow, barrierHigh, rebate,
                              type, strike, discounts) {
        (void)diffProcess;
        (void)sequenceGen;
    }

    Real operator()(const Path& path) const override;

  private:
    DoubleBarrier::Type barrierType_;
    Real barrierLow_;
    Real barrierHigh_;
    Real rebate_;
    PlainVanillaPayoff payoff_;
    std::vector<DiscountFactor> discounts_;
};

}

#define QL_REQUIRE(condition, message)                                      \
    do {                                                                     \
        if (!(condition))                                                    \
            throw std::runtime_error(std::string(message));                  \
    } while (false)

#define QL_FAIL(message) throw std::runtime_error(std::string(message))

#endif

