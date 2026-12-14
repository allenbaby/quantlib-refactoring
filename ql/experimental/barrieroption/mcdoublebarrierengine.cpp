/* -*- mode: c++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */

/*
 Copyright (C) 2020 Lew Wei Hao

 This file is part of QuantLib, a free-software/open-source library
 for financial quantitative analysts and developers - http://quantlib.org/

 QuantLib is free software: you can redistribute it and/or modify it
 under the terms of the QuantLib license.  You should have received a
 copy of the license along with this program; if not, please email
 <quantlib-dev@lists.sf.net>. The license is also available online at
 <http://quantlib.org/license.shtml>.

 This program is distributed in the hope that it will be useful, but WITHOUT
 ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 FOR A PARTICULAR PURPOSE.  See the license for more details.
*/

#include <ql/experimental/barrieroption/mcdoublebarrierengine.hpp>

namespace QuantLib {

    namespace {

        Size firstBarrierHit(const Path& path,
                             Real barrierLow,
                             Real barrierHigh) {
            for (Size i = 1; i < path.length(); ++i) {
                const Real price = path[i];
                if (price >= barrierHigh || price <= barrierLow)
                    return i;
            }
            return Null<Size>();
        }

    }

    DoubleBarrierPathPricer::DoubleBarrierPathPricer(
        DoubleBarrier::Type barrierType,
        Real barrierLow,
        Real barrierHigh,
        Real rebate,
        Option::Type type,
        Real strike,
        const std::vector<DiscountFactor>& discounts,
        const ext::shared_ptr<StochasticProcess1D>& diffProcess,
        const PseudoRandom::ursg_type& sequenceGen)
        : barrierType_(barrierType), barrierLow_(barrierLow), barrierHigh_(barrierHigh),
          rebate_(rebate), diffProcess_(diffProcess),
          sequenceGen_(sequenceGen), payoff_(type, strike),
          discounts_(discounts) {
        QL_REQUIRE(strike>=0.0,
                   "strike less than zero not allowed");
        QL_REQUIRE(barrierLow>0.0,
                   "low barrier less/equal zero not allowed");
        QL_REQUIRE(barrierHigh>0.0,
                   "high barrier less/equal zero not allowed");
    }

    Real DoubleBarrierPathPricer::operator()(const Path& path) const {
        static Size null = Null<Size>();
        Size n = path.length();
        QL_REQUIRE(n>1, "the path cannot be empty");

        TimeGrid timeGrid = path.timeGrid();
        std::vector<Real> u = sequenceGen_.nextSequence().value;

        bool activeOnHit;
        switch (barrierType_) {
            case DoubleBarrier::KnockOut:
                activeOnHit = false;
                break;
            case DoubleBarrier::KnockIn:
                activeOnHit = true;
                break;
            default:
                QL_FAIL("unknown barrier type");
        }

        const Size knockNode = firstBarrierHit(path, barrierLow_, barrierHigh_);
        const bool barrierWasHit = knockNode != null;
        const bool isOptionActive = activeOnHit == barrierWasHit;

        if (isOptionActive) {
            return payoff_(path.back()) * discounts_.back();
        } else {
            switch (barrierType_) {
                case DoubleBarrier::KnockOut:
                    return rebate_*discounts_[knockNode];
                case DoubleBarrier::KnockIn:
                    return rebate_*discounts_.back();
                default:
                    QL_FAIL("unknown barrier type");
            }
        }
    }

}
