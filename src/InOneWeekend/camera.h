#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include "vec3.h"

const colour WHITE = colour(1.0, 1.0, 1.0);
const colour BLUE = colour(0.5, 0.7, 1.0);

class camera {
    public:
        double aspect_ratio = 1.0;
        int image_width = 100;
        int samples_per_pixel = 10; // random samples per pixel
        int max_depth = 10; // max number of ray bounces

        double vfov = 90; // vertical view angle (FOV)
        point3 lookfrom = point3(0, 0, 0);
        point3 lookat   = point3(0, 0, -1);
        vec3   vup      = vec3(0, 1, 0);

        double defocus_angle = 0;
        double focus_dist = 10;

        void render(const hittable& world) {
            initialize();

            std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

            for (int j = 0; j < image_height; j++) {
                std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
                for (int i = 0; i < image_width; i++) {
                    colour pixel_colour = WHITE;
                    for (int sample = 0; sample < samples_per_pixel; sample++) {
                        ray r = get_ray(i, j);
                        pixel_colour += ray_colour(r, max_depth, world);
                    }
                    write_colour(std::cout, pixel_samples_scale * pixel_colour);
                }
            }

            std::clog << "\rDone.                   \n";
        }
    
    private:
        bool initialized = false;
        int image_height = 0;

        double pixel_samples_scale; // colour scale factor for a sum of pixel samples

        point3 camera_center;
        vec3 pixel_delta_u, pixel_delta_v;
        vec3 pixel00_loc;
        vec3 u, v, w; // basis vectors
        vec3 defocus_disk_u; // horizontal radius
        vec3 defocus_disk_v; // vertical radius

        void initialize() {
            if (initialized) return;

            image_height = int(image_width / aspect_ratio);
            image_height = (image_height < 1) ? 1 : image_height;

            pixel_samples_scale = 1.0 / samples_per_pixel;

            camera_center = lookfrom;

            double theta = degrees_to_radians(vfov);
            double h = std::tan(theta / 2);
            double viewport_height = 2 * h * focus_dist;
            auto viewport_width = viewport_height * (double(image_width) / image_height);

            // calculate basis vectors for camera coordinate frame
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            vec3 viewport_u = viewport_width * u;
            vec3 viewport_v = viewport_height * -v;

            pixel_delta_u = viewport_u / image_width;
            pixel_delta_v = viewport_v / image_height;

            auto viewport_upper_left =
                camera_center - (focus_dist) * w - 0.5 * (viewport_u + viewport_v);
            pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

            auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
            defocus_disk_u = u * defocus_radius;
            defocus_disk_v = v * defocus_radius;

            initialized = true;
        }

        ray get_ray(int i, int j) const {
            auto offset = sample_square();
            auto pixel_sample = pixel00_loc
                                + (i + offset.x()) * pixel_delta_u
                                + (j + offset.y()) * pixel_delta_v;
            auto ray_origin = (defocus_angle <= 0) ? camera_center : defocus_disk_sample();
            auto ray_direction = pixel_sample - ray_origin;

            return ray(ray_origin, ray_direction);
        }

        vec3 sample_square() const {
            // returns the vector to a random point in the [-0.5, -0.5] - [0.5. 0.5] range
            return vec3(random_double() - 0.5, random_double() - 0.5, 0);
        }

        point3 defocus_disk_sample() const {
            auto p = random_in_unit_disk();
            return camera_center + p[0] * defocus_disk_u + p[1] * defocus_disk_v;
        }

        colour ray_colour(const ray& r, int depth, const hittable& world) const {
            if (depth <= 0)
                return colour(0, 0, 0);

            hit_record rec;

            if (world.hit(r, interval(0.001, infinity), rec)) {
                ray scattered;
                colour attenuation;
                if (rec.mat->scatter(r, rec, attenuation, scattered))
                    return attenuation * ray_colour(scattered, depth - 1, world);
                // return black if incident ray is absorbed
                return colour(0, 0, 0);
            }

            vec3 unit_direction = unit_vector(r.direction());

            // Q: what's with this weird formula for a?
            // A: this function depends on the y-coord after normalization (so -1.0 < y < 1.0)
            //    but we need 0 < a < 1, so we add 1.0 and divide by 2
            auto a = 0.5 * (unit_direction.y() + 1.0);
            return (1-a) * WHITE + a * BLUE;
        }
};

#endif
