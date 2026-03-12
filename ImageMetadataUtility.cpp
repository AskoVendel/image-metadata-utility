#include <iostream>
#include <unistd.h>
#include <filesystem>
#include <algorithm>
#include <fnmatch.h>
#include <exiv2/exiv2.hpp>

namespace fs = std::filesystem;

void usage(const char* prog_name) {
    std::cerr << "Usage: " << prog_name << " [options] <folder> [filter]\n"
        << "Options:\n"
        << "  -h           Show help\n"
        << "  -m           Print EXIF metadata\n"
        << "  -c <model>   Filter by camera model\n"
        << "  -d <date>    Filter by capture date (YYYY:MM:DD)\n"
        << "Arguments:\n"
        << "  folder       Path to folder to search\n"
        << "  filter       Optional wildcard (e.g. \"*cat*.jpeg\")\n";
}

bool is_jpeg(const fs::directory_entry &entry) {
    if (!entry.is_regular_file()) {
        return false;
    }

    std::string ext = entry.path().extension();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext == ".jpeg" || ext == ".jpg";
}

void parse_exif(const std::string& filepath, const std::string& model_filter, const std::string& date_filter) {
    std::string model;
    std::string date;

    try {
        Exiv2::Image::AutoPtr image = Exiv2::ImageFactory::open(filepath);

        if (!image.get()) {
            return;
        }

        image->readMetadata();
        Exiv2::ExifData& exifData = image->exifData();

        if (exifData.empty()) {
            return;
        }

        if (!model_filter.empty()) {
            auto it = exifData.findKey(Exiv2::ExifKey("Exif.Image.Model"));
            if (it == exifData.end())  {
                return;
            }

            std::string model_value = it->value().toString();
            if (fnmatch(model_filter.c_str(), model_value.c_str(), FNM_CASEFOLD) != 0) {
                return;
            }
        }

        if (!date_filter.empty()) {
            auto it = exifData.findKey(Exiv2::ExifKey("Exif.Photo.DateTimeOriginal"));
            if (it == exifData.end() || it->value().toString().substr(0, 10) != date_filter) {
                return;
            }
        }

        auto m = exifData.findKey(Exiv2::ExifKey("Exif.Image.Model"));
        if (m != exifData.end()) {
        model = m->value().toString();
        }

        auto d = exifData.findKey(Exiv2::ExifKey("Exif.Photo.DateTimeOriginal"));
        if (d != exifData.end()) {
        date = d->value().toString().substr(0, 10);
        }

        std::cout << filepath << " " << model << " " << date << "\n";


    }
    catch (Exiv2::Error& e) {
        std::cerr << "  [EXIF error] " << e.what() << "\n";
        
    }
}

int main(int argc, char* argv[]) {
    int opt;
    bool show_metadata = false;
    std::string camera_model_filter;
    std::string capture_date_filter;

    while ((opt = getopt(argc, argv, "hmc:d:")) != -1) {
        switch (opt) {
        case 'h':
            usage(argv[0]);
            return EXIT_SUCCESS;
        case 'm':
            show_metadata = true;
            break;
        case 'c':
            camera_model_filter = optarg;
            break;
        case 'd':
            capture_date_filter = optarg;
            break;
        default:
            usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (optind >= argc) {
        std::cerr << "Error: No input folder specified.\n";
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    std::string folder_path = argv[optind];

    if (!fs::exists(folder_path) || !fs::is_directory(folder_path)) {
        std::cerr << "Error: '" << folder_path << "' is not a valid folder.\n";
        return EXIT_FAILURE;
    }

    std::string name_filter;
    if (optind + 1 < argc) {
        name_filter = argv[optind + 1];
    }

    for (const auto& entry : fs::recursive_directory_iterator(folder_path)) {
        if (is_jpeg(entry)) {
            std::string filename = entry.path().filename().string();

            if (!name_filter.empty() &&
                fnmatch(name_filter.c_str(), filename.c_str(), FNM_CASEFOLD) != 0) {
                continue;
            }

            if (show_metadata) {
                if (!camera_model_filter.empty() || !capture_date_filter.empty()) {
                    parse_exif(entry.path().string(), camera_model_filter, capture_date_filter);
                }
                else {
                    parse_exif(entry.path().string(), "", "");
                }
            }
            else {
                std::cout << entry.path().string() << "\n";
            }

        }
    }

    return EXIT_SUCCESS;
}