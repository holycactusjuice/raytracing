#include "rtweekend.h"

#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"

const colour WHITE = colour(1.0, 1.0, 1.0);
const colour BLUE = colour(0.5, 0.7, 1.0);

colour ray_colour(const ray& r, const hittable& world) {
    hit_record rec;

    if (world.hit(r, interval(0, infinity), rec)) {
        // Q: why do we return this value? seems like an "average" of the normal and white
        // A: it's more of a remapping trick. rec.normal is a unit vector, and we want to map
        //    it to a colour. so we add WHITE and divide by 2 to shift the range of its values
        return 0.5 * (rec.normal + WHITE);
    }

    vec3 unit_direction = unit_vector(r.direction());
    // Q: what's with this weird formula for a?
    // A: this function depends on the y-coord after normalization (so -1.0 < y < 1.0)
    //    but we need 0 < a < 1, so we add 1.0 and divide by 2
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1-a) * WHITE + a * BLUE;
}

int main() {

    // Image
    // dimensions must be int

    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 400;

    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height; // must be > 1

    // World

    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));

    // Camera
    auto focal_length = 1.0;
    auto viewport_height = 2.0;
    auto viewport_width = viewport_height * (double(image_width) / image_height);
    auto camera_center = point3(0, 0, 0);

    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0); // negative since y-axis goes up but V_v goes down

    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    auto viewport_upper_left = camera_center - vec3(0, 0, focal_length) - viewport_u / 2 - viewport_v / 2;
    auto pixel00_loc = viewport_upper_left + pixel_delta_u / 2 + pixel_delta_v / 2;

    // Render

    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int i = 0; i < image_height; i++) {
        std::clog << "\rScanlines remaining: " << (image_height - i) << ' ' << std::flush;
        for (int j = 0; j < image_width; j++) {
            // i goes down, j goes right

            auto pixel_center = pixel00_loc + (i * pixel_delta_v) + (j * pixel_delta_u);
            auto ray_direction = pixel_center - camera_center; // could make this a unit vector
            ray r(camera_center, ray_direction);

            colour pixel_colour = ray_colour(r, world);

            write_colour(std::cout, pixel_colour);
        }
    }

    std::clog << "\rDone.                   \n";
}
