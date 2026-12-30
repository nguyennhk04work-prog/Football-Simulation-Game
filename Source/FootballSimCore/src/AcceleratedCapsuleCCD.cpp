#include "FootballSimCore/Collision.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace footballsim {
namespace {
using Poly = std::array<long double, 5>;

[[nodiscard]] long double dot3(long double ax, long double ay, long double az,
                               long double bx, long double by, long double bz) noexcept {
    return ax * bx + ay * by + az * bz;
}

[[nodiscard]] Poly addPoly(const Poly& a, const Poly& b) noexcept {
    Poly r{}; for (std::size_t i=0;i<5;++i) r[i]=a[i]+b[i]; return r;
}
[[nodiscard]] Poly subtractPoly(const Poly& a, const Poly& b) noexcept {
    Poly r{}; for (std::size_t i=0;i<5;++i) r[i]=a[i]-b[i]; return r;
}
[[nodiscard]] Poly multiplyPoly(const Poly& a, const Poly& b) {
    Poly r{};
    for (std::size_t i=0;i<5;++i) for (std::size_t j=0;j+i<5;++j) r[i+j]+=a[i]*b[j];
    for (std::size_t i=0;i<5;++i) if (!std::isfinite(r[i])) throw std::overflow_error("quartic coefficient overflow");
    return r;
}
[[nodiscard]] Poly scalePoly(const Poly& a, long double s) noexcept {
    Poly r{}; for (std::size_t i=0;i<5;++i) r[i]=a[i]*s; return r;
}
[[nodiscard]] long double evaluate(const Poly& p, long double x) noexcept {
    return ((((p[4]*x+p[3])*x+p[2])*x+p[1])*x+p[0]);
}
[[nodiscard]] long double evalScale(const Poly& p, long double x) noexcept {
    long double s=0, power=1;
    for (long double c:p) { s+=std::abs(c)*power; power*=std::abs(x); }
    return s;
}
[[nodiscard]] bool nearZero(const Poly& p, long double x) noexcept {
    return std::abs(evaluate(p,x)) <= 128.0L*std::numeric_limits<long double>::epsilon()*evalScale(p,x);
}
[[nodiscard]] bool rootsNearlyEqual(long double a, long double b,
                                      long double multiplier) noexcept {
    if (a == b) return true;
    const long double scale = std::max(std::abs(a), std::abs(b));
    return scale > 0.0L &&
        std::abs(a - b) <= multiplier * std::numeric_limits<long double>::epsilon() * scale;
}
void deduplicateSortedRoots(std::vector<long double>& values,
                           long double multiplier) {
    // Compact in place: roots are already sorted, so a second vector only
    // adds a transient heap allocation to every recursive root-solver call.
    std::size_t uniqueCount = 0U;
    for (const long double value : values) {
        if (uniqueCount == 0U ||
            !rootsNearlyEqual(values[uniqueCount - 1U], value, multiplier)) {
            values[uniqueCount] = value;
            ++uniqueCount;
        }
    }
    values.resize(uniqueCount);
}
[[nodiscard]] int degree(const Poly& p) noexcept {
    for (int i=4;i>0;--i) if (p[static_cast<std::size_t>(i)]!=0.0L) return i;
    return 0;
}
[[nodiscard]] const std::vector<long double>& rootsIn(
    const Poly& p, long double lo, long double hi,
    AcceleratedCapsuleCcdWorkspace& workspace, std::size_t depth = 0U) {
    if (depth >= workspace.rootBuffers.size()) {
        throw std::logic_error("quartic root solver recursion depth exceeded");
    }
    auto& roots = workspace.roots[depth];
    roots.clear();
    const int n=degree(p);
    if (n==0) return roots;
    if (n==1) {
        const long double x=-p[0]/p[1];
        if (std::isfinite(x) && x>=lo && x<=hi) roots.push_back(x);
        return roots;
    }
    Poly derivative{};
    for (int i=1;i<=n;++i) derivative[static_cast<std::size_t>(i-1)]=
        static_cast<long double>(i)*p[static_cast<std::size_t>(i)];
    const auto& critical=rootsIn(derivative,lo,hi,workspace,depth+1U);
    auto& cuts=workspace.partitionBuffers[depth];
    cuts.clear();
    cuts.push_back(lo);
    cuts.insert(cuts.end(),critical.begin(),critical.end());
    cuts.push_back(hi);
    std::sort(cuts.begin(),cuts.end());
    deduplicateSortedRoots(cuts, 32.0L);
    for (long double x:cuts) if (nearZero(p,x)) roots.push_back(x);
    for (std::size_t i=1;i<cuts.size();++i) {
        long double a=cuts[i-1], b=cuts[i];
        long double fa=evaluate(p,a), fb=evaluate(p,b);
        if (!std::isfinite(fa)||!std::isfinite(fb)) throw std::overflow_error("quartic evaluation overflow");
        if ((fa<0.0L && fb<0.0L)||(fa>0.0L && fb>0.0L)||fa==0.0L||fb==0.0L) continue;
        // A valid root can be far below 1e-160 when finite double
        // velocities and durations are multiplied. Refine until adjacent
        // representable values (or the conservative input-range bound).
        for (int iteration=0;iteration<4096;++iteration) {
            const long double m=(a+b)*0.5L;
            if (m==a||m==b) break;
            const long double fm=evaluate(p,m);
            if (!std::isfinite(fm)) throw std::overflow_error("quartic refinement overflow");
            if (fm==0.0L) { a=m; b=m; break; }
            if ((fa<0.0L && fm>0.0L)||(fa>0.0L && fm<0.0L)) { b=m; fb=fm; }
            else { a=m; fa=fm; }
        }
        roots.push_back((a+b)*0.5L);
    }
    std::sort(roots.begin(),roots.end());
    deduplicateSortedRoots(roots, 128.0L);
    return roots;
}
[[nodiscard]] Poly squaredLengthMinusRadius(const Poly& x,const Poly& y,const Poly& z,long double r) {
    return subtractPoly(addPoly(addPoly(multiplyPoly(x,x),multiplyPoly(y,y)),multiplyPoly(z,z)),
                        Poly{r*r,0,0,0,0});
}
} // namespace

std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity
) {
    AcceleratedCapsuleCcdWorkspace workspace;
    return sweepAcceleratedSphereAgainstTranslatingCapsule(
        startCenter, initialVelocity, acceleration, durationSeconds, movingRadius,
        startCapsule, capsuleVelocity, workspace);
}

std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity, AcceleratedCapsuleCcdWorkspace& workspace
) {
    if (!startCenter.isFinite() || !initialVelocity.isFinite() || !acceleration.isFinite() ||
        !capsuleVelocity.isFinite() || !std::isfinite(durationSeconds) || durationSeconds<0.0 ||
        !std::isfinite(movingRadius) || movingRadius<=0.0) {
        throw std::invalid_argument("accelerated sphere-capsule motion inputs are invalid");
    }
    if (!startCapsule.segmentStart.isFinite() || !startCapsule.segmentEnd.isFinite() ||
        !std::isfinite(startCapsule.radius) || startCapsule.radius<=0.0) {
        throw std::invalid_argument("capsule geometry is invalid");
    }
    const long double T=durationSeconds;
    const long double rx=static_cast<long double>(startCenter.x)-startCapsule.segmentStart.x;
    const long double ry=static_cast<long double>(startCenter.y)-startCapsule.segmentStart.y;
    const long double rz=static_cast<long double>(startCenter.z)-startCapsule.segmentStart.z;
    const long double vx=(static_cast<long double>(initialVelocity.x)-capsuleVelocity.x)*T;
    const long double vy=(static_cast<long double>(initialVelocity.y)-capsuleVelocity.y)*T;
    const long double vz=(static_cast<long double>(initialVelocity.z)-capsuleVelocity.z)*T;
    const long double ax=0.5L*acceleration.x*T*T;
    const long double ay=0.5L*acceleration.y*T*T;
    const long double az=0.5L*acceleration.z*T*T;
    const long double dx=static_cast<long double>(startCapsule.segmentEnd.x)-startCapsule.segmentStart.x;
    const long double dy=static_cast<long double>(startCapsule.segmentEnd.y)-startCapsule.segmentStart.y;
    const long double dz=static_cast<long double>(startCapsule.segmentEnd.z)-startCapsule.segmentStart.z;
    // Finite double inputs can still produce unrepresentable differences or
    // motion coefficients when long double has the same range as double
    // (notably MSVC). Reject those geometries deterministically rather than
    // allowing infinities/NaNs to enter the quartic solver.
    if (!std::isfinite(rx) || !std::isfinite(ry) || !std::isfinite(rz) ||
        !std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz) ||
        !std::isfinite(ax) || !std::isfinite(ay) || !std::isfinite(az) ||
        !std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(dz)) {
        throw std::overflow_error("accelerated capsule relative geometry is not representable");
    }
    // Build a unit axis before projecting. Squaring a valid long segment
    // can overflow even long double on MSVC, where long double == double.
    const long double segmentScale=std::max({std::abs(dx),std::abs(dy),std::abs(dz)});
    const long double scaledDx=segmentScale>0.0L?dx/segmentScale:0.0L;
    const long double scaledDy=segmentScale>0.0L?dy/segmentScale:0.0L;
    const long double scaledDz=segmentScale>0.0L?dz/segmentScale:0.0L;
    const long double scaledLength=std::sqrt(dot3(
        scaledDx,scaledDy,scaledDz,scaledDx,scaledDy,scaledDz));
    const long double segmentLength=segmentScale*scaledLength;
    if (!std::isfinite(segmentLength)) {
        throw std::overflow_error("accelerated capsule segment length is not representable");
    }
    const long double ux=scaledLength>0.0L?scaledDx/scaledLength:0.0L;
    const long double uy=scaledLength>0.0L?scaledDy/scaledLength:0.0L;
    const long double uz=scaledLength>0.0L?scaledDz/scaledLength:0.0L;
    const long double R=static_cast<long double>(movingRadius)+startCapsule.radius;
    const Poly qx{rx,vx,ax,0,0}, qy{ry,vy,ay,0,0}, qz{rz,vz,az,0,0};
    if (durationSeconds==0.0) {
        const auto c=querySphereCapsuleContact({startCenter,movingRadius},startCapsule);
        return c ? std::optional<SweptSphereHit>{SweptSphereHit{0.0,*c}} : std::nullopt;
    }
    const auto initial=querySphereCapsuleContact({startCenter,movingRadius},startCapsule);
    // Scale the overlap tolerance from local geometry, not absolute world
    // coordinates. Translating an otherwise identical collision must not turn
    // a real penetration into a round-off-sized overlap.
    // Initial-contact round-off is governed by the local contact scale.
    // Including the capsule's full segment length here would let a very long
    // capsule hide a small but representable radial penetration.
    const double combinedRadius = movingRadius + startCapsule.radius;
    const double initialSeparation = std::max(
        0.0, combinedRadius - (initial ? initial->penetration : 0.0)
    );
    const double overlapScale = std::max(combinedRadius, initialSeparation);
    const double overlapTolerance =
        64.0 * std::numeric_limits<double>::epsilon() * overlapScale;
    if (initial && initial->penetration > overlapTolerance)
        return SweptSphereHit{0.0,*initial};
    if (initial) {
        const long double qx0=static_cast<long double>(startCenter.x)-startCapsule.segmentStart.x;
        const long double qy0=static_cast<long double>(startCenter.y)-startCapsule.segmentStart.y;
        const long double qz0=static_cast<long double>(startCenter.z)-startCapsule.segmentStart.z;
        const long double axial0=dot3(qx0,qy0,qz0,ux,uy,uz);
        const long double axialClamped=std::clamp(axial0,0.0L,segmentLength);
        const long double nx=qx0-ux*axialClamped;
        const long double ny=qy0-uy*axialClamped;
        const long double nz=qz0-uz*axialClamped;
        const long double approach=dot3(nx,ny,nz,
            static_cast<long double>(initialVelocity.x)-capsuleVelocity.x,
            static_cast<long double>(initialVelocity.y)-capsuleVelocity.y,
            static_cast<long double>(initialVelocity.z)-capsuleVelocity.z);
        if (approach<=0.0L) return SweptSphereHit{0.0,*initial};
    }

    workspace.intervalCuts.clear();
    auto& cuts = workspace.intervalCuts;
    cuts.push_back(0.0L);
    cuts.push_back(1.0L);
    Poly projection{};
    if (segmentLength>0.0L) {
        projection=scalePoly(addPoly(addPoly(scalePoly(qx,ux),scalePoly(qy,uy)),
                                     scalePoly(qz,uz)),1.0L/segmentLength);
        const auto& a=rootsIn(projection,0.0L,1.0L,workspace);
        cuts.insert(cuts.end(),a.begin(),a.end());
        Poly endBoundary=projection; endBoundary[0]-=1.0L;
        const auto& b=rootsIn(endBoundary,0.0L,1.0L,rootWorkspace);
        cuts.insert(cuts.end(),b.begin(),b.end());
    }
    std::sort(cuts.begin(),cuts.end());
    deduplicateSortedRoots(cuts, 128.0L);

    long double earliest=std::numeric_limits<long double>::infinity();
    for (std::size_t i=1;i<cuts.size();++i) {
        const long double lo=cuts[i-1], hi=cuts[i], mid=(lo+hi)*0.5L;
        Poly x=qx,y=qy,z=qz;
        if (segmentLength>0.0L) {
            const long double axial=evaluate(projection,mid)*segmentLength;
            if (axial<=0.0L) { x[0]=rx; y[0]=ry; z[0]=rz; }
            else if (axial>=segmentLength) {
                x[0]=rx-ux*segmentLength;
                y[0]=ry-uy*segmentLength;
                z[0]=rz-uz*segmentLength;
            } else {
                const Poly axialDistance=scalePoly(projection,segmentLength);
                x=subtractPoly(qx,scalePoly(axialDistance,ux));
                y=subtractPoly(qy,scalePoly(axialDistance,uy));
                z=subtractPoly(qz,scalePoly(axialDistance,uz));
            }
        }
        const Poly distance=squaredLengthMinusRadius(x,y,z,R);
        const auto& candidates=rootsIn(distance,lo,hi,rootWorkspace);
        for (long double u:candidates) {
            if (u<0.0L || u>1.0L || u>=earliest) continue;
            const long double axial=segmentLength>0.0L
                ?std::clamp(evaluate(projection,u)*segmentLength,0.0L,segmentLength):0.0L;
            const long double cx=rx+vx*u+ax*u*u;
            const long double cy=ry+vy*u+ay*u*u;
            const long double cz=rz+vz*u+az*u*u;
            const long double nx=cx-ux*axial, ny=cy-uy*axial, nz=cz-uz*axial;
            const long double nl=std::sqrt(nx*nx+ny*ny+nz*nz);
            if (!(nl>0.0L)) continue;
            const long double radialVelocity=dot3(nx,ny,nz,
                vx+2.0L*ax*u,
                vy+2.0L*ay*u,
                vz+2.0L*az*u);
            // Ignore roots that leave an initial (possibly round-off-sized)
            // overlap. A later root with inward radial velocity is a genuine
            // re-contact and must remain eligible.
            if (radialVelocity > 0.0L) continue;
            if (u==0.0L && initial && initial->penetration==0.0 && radialVelocity>=0.0L) continue;
            earliest=u;
            break;
        }
    }
    if (!std::isfinite(earliest)) return std::nullopt;

    const long double t=earliest*T;
    const long double bx=static_cast<long double>(startCenter.x)+initialVelocity.x*t+0.5L*acceleration.x*t*t;
    const long double by=static_cast<long double>(startCenter.y)+initialVelocity.y*t+0.5L*acceleration.y*t*t;
    const long double bz=static_cast<long double>(startCenter.z)+initialVelocity.z*t+0.5L*acceleration.z*t*t;
    const long double px=static_cast<long double>(startCapsule.segmentStart.x)+capsuleVelocity.x*t;
    const long double py=static_cast<long double>(startCapsule.segmentStart.y)+capsuleVelocity.y*t;
    const long double pz=static_cast<long double>(startCapsule.segmentStart.z)+capsuleVelocity.z*t;
    const long double qxw=bx-px,qyw=by-py,qzw=bz-pz;
    const long double axial=std::clamp(dot3(qxw,qyw,qzw,ux,uy,uz),
                                       0.0L,segmentLength);
    const long double cx=px+ux*axial,cy=py+uy*axial,cz=pz+uz*axial;
    const long double nx=bx-cx,ny=by-cy,nz=bz-cz;
    const long double length=std::sqrt(nx*nx+ny*ny+nz*nz);
    if (!(length>0.0L)) throw std::runtime_error("accelerated capsule CCD contact normal is numerically indeterminate");
    const Vec3 normal{static_cast<double>(nx/length),static_cast<double>(ny/length),static_cast<double>(nz/length)};
    const Vec3 point{static_cast<double>(cx+nx/length*startCapsule.radius),
                     static_cast<double>(cy+ny/length*startCapsule.radius),
                     static_cast<double>(cz+nz/length*startCapsule.radius)};
    const double fraction=static_cast<double>(earliest);
    if (!normal.isFinite()||!point.isFinite()||!std::isfinite(fraction))
        throw std::overflow_error("accelerated sphere-capsule contact geometry overflowed");
    return SweptSphereHit{fraction,ContactGeometry{normal,point,0.0}};
}
} // namespace footballsim
