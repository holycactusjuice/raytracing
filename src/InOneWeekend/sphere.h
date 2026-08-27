#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include <cmath>

class sphere : public hittable {
    public:
        sphere(
            const point3& center,
            double radius,
            shared_ptr<material> mat
        ) : center(center), radius(std::fmax(0, radius)), mat(mat) {}

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            vec3 oc = center - r.origin();
            auto a = r.direction().length_squared();
            auto h = dot(r.direction(), oc);
            auto c = oc.length_squared() - radius * radius;

            auto discriminant = h*h - a*c;
            if (discriminant < 0) return false;

            auto sqrtd = std::sqrt(discriminant);

            // find nearest root in range
            auto root = (h - sqrtd) / a;
            if (root <= ray_t.min || ray_t.max <= root) {
                root = (h + sqrtd) / a;
                if (root <= ray_t.min || ray_t.max <= root)
                    return false;
            }

            rec.t = root;
            rec.p = r.at(rec.t);

            vec3 outward_normal = (rec.p - center) / radius; // normalized
            rec.set_face_normal(r, outward_normal);
            rec.mat = mat;

            return true;
        }

    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;
};

#endif
