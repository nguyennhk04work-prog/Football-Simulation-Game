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
    std::vector<long double> uniqueValues;
    uniqueValues.reserve(values.size());
    for (const long double value : values) {
        if (uniqueValues.empty() ||
            !rootsNearlyEqual(uniqueValues.back(), value, multiplier)) {
            uniqueValues.push_back(value);
        }
    }
    values.swap(uniqueValues);
}
[[nodiscard]] int degree(const Poly& p) noexcept {
    for (int i=4;i>0;--i) if (p[static_cast<std::size_t>(i)]!=0.0L) return i;
    return 0;
}
[[nodiscard]] std::vector<long double> rootsIn(const Poly& p, long double lo, long double hi) {
    const int n=degree(p);
    std::vector<long double> roots;
    if (n==0) return roots;
    if (n==1) {
        const long double x=-p[0]/p[1];
        if (std::isfinite(x) && x>=lo && x<=hi) roots.push_back(x);
        return roots;
    }
    Poly derivative{};
    for (int i=1;i<=n;++i) derivative[static_cast<std::size_t>(i-1)]=
        static_cast<long double>(i)*p[static_cast<std::size_t>(i)];
    auto critical=rootsIn(derivative,lo,hi);
    std::vector<long double> cuts{lo};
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
[[nodiscard]] long double clamp01(long double x) noexcept { return std::clamp(x,0.0L,1.0L); }
} // namespace

std::optional<SweptSphereHit> sweepAcceleratedSphereAgainstTranslatingCapsule(
    const Vec3& startCenter, const Vec3& initialVelocity, const Vec3& acceleration,
    double durationSeconds, double movingRadius, const CapsuleCollider& startCapsule,
    const Vec3& capsuleVelocity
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
    const long double d2=dot3(dx,dy,dz,dx,dy,dz);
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
    const double geometryScale = std::max({
        std::abs(startCenter.x - startCapsule.segmentStart.x),
        std::abs(startCenter.y - startCapsule.segmentStart.y),
        std::abs(startCenter.z - startCapsule.segmentStart.z),
        std::abs(startCapsule.segmentEnd.x - startCapsule.segmentStart.x),
        std::abs(startCapsule.segmentEnd.y - startCapsule.segmentStart.y),
        std::abs(startCapsule.segmentEnd.z - startCapsule.segmentStart.z),
        movingRadius, startCapsule.radius
    });
    const double overlapTolerance =
        64.0 * std::numeric_limits<double>::epsilon() * geometryScale;
    if (initial && initial->penetration > overlapTolerance)
        return SweptSphereHit{0.0,*initial};
    if (initial) {
        const long double sx=static_cast<long double>(startCapsule.segmentEnd.x)-startCapsule.segmentStart.x;
        const long double sy=static_cast<long double>(startCapsule.segmentEnd.y)-startCapsule.segmentStart.y;
        const long double sz=static_cast<long double>(startCapsule.segmentEnd.z)-startCapsule.segmentStart.z;
        const long double s2=sx*sx+sy*sy+sz*sz;
        const long double qx0=static_cast<long double>(startCenter.x)-startCapsule.segmentStart.x;
        const long double qy0=static_cast<long double>(startCenter.y)-startCapsule.segmentStart.y;
        const long double qz0=static_cast<long double>(startCenter.z)-startCapsule.segmentStart.z;
        const long double f0=s2>0.0L?clamp01(dot3(qx0,qy0,qz0,sx,sy,sz)/s2):0.0L;
        const long double nx=qx0-sx*f0, ny=qy0-sy*f0, nz=qz0-sz*f0;
        const long double approach=dot3(nx,ny,nz,
            static_cast<long double>(initialVelocity.x)-capsuleVelocity.x,
            static_cast<long double>(initialVelocity.y)-capsuleVelocity.y,
            static_cast<long double>(initialVelocity.z)-capsuleVelocity.z);
        if (approach<=0.0L) return SweptSphereHit{0.0,*initial};
    }

    std::vector<long double> cuts{0.0L,1.0L};
    Poly projection{};
    if (d2>0.0L) {
        projection=scalePoly(addPoly(addPoly(scalePoly(qx,dx),scalePoly(qy,dy)),scalePoly(qz,dz)),1.0L/d2);
        auto a=rootsIn(projection,0.0L,1.0L);
        Poly endBoundary=projection; endBoundary[0]-=1.0L;
        auto b=rootsIn(endBoundary,0.0L,1.0L);
        cuts.insert(cuts.end(),a.begin(),a.end()); cuts.insert(cuts.end(),b.begin(),b.end());
    }
    std::sort(cuts.begin(),cuts.end());
    deduplicateSortedRoots(cuts, 128.0L);

    long double earliest=std::numeric_limits<long double>::infinity();
    for (std::size_t i=1;i<cuts.size();++i) {
        const long double lo=cuts[i-1], hi=cuts[i], mid=(lo+hi)*0.5L;
        Poly x=qx,y=qy,z=qz;
        if (d2>0.0L) {
            const long double s=evaluate(projection,mid);
            if (s<=0.0L) { x[0]=rx; y[0]=ry; z[0]=rz; }
            else if (s>=1.0L) { x[0]=rx-dx; y[0]=ry-dy; z[0]=rz-dz; }
            else {
                const Poly along=scalePoly(projection,1.0L);
                x=subtractPoly(qx,scalePoly(along,dx));
                y=subtractPoly(qy,scalePoly(along,dy));
                z=subtractPoly(qz,scalePoly(along,dz));
            }
        }
        const Poly distance=squaredLengthMinusRadius(x,y,z,R);
        const auto candidates=rootsIn(distance,lo,hi);
        for (long double u:candidates) {
            if (u<0.0L || u>1.0L || u>=earliest) continue;
            const long double s=d2>0.0L?clamp01(evaluate(projection,u)):0.0L;
            const long double cx=rx+vx*u+ax*u*u;
            const long double cy=ry+vy*u+ay*u*u;
            const long double cz=rz+vz*u+az*u*u;
            const long double nx=cx-dx*s, ny=cy-dy*s, nz=cz-dz*s;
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
    const long double sx=static_cast<long double>(startCapsule.segmentEnd.x)-startCapsule.segmentStart.x;
    const long double sy=static_cast<long double>(startCapsule.segmentEnd.y)-startCapsule.segmentStart.y;
    const long double sz=static_cast<long double>(startCapsule.segmentEnd.z)-startCapsule.segmentStart.z;
    const long double seg2=sx*sx+sy*sy+sz*sz;
    const long double qxw=bx-px,qyw=by-py,qzw=bz-pz;
    const long double f=seg2>0.0L?clamp01(dot3(qxw,qyw,qzw,sx,sy,sz)/seg2):0.0L;
    const long double cx=px+sx*f,cy=py+sy*f,cz=pz+sz*f;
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
