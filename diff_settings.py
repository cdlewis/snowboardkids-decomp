import os


def add_custom_arguments(parser):
    parser.add_argument("--version", choices=("us", "jp", "pal"), default=os.environ.get("VERSION", "us"))


def apply(config, args):
    version = args.version
    if version not in ("us", "jp", "pal"):
        raise ValueError("VERSION must be us, jp or pal")
    suffix = f".{version}" if version != "us" else ""
    build_dir = f"build/{version}" if version != "us" else "build"
    config["baseimg"] = f"snowboardkids{suffix}.z64"
    config["myimg"] = f"{build_dir}/snowboardkids.z64"
    config["mapfile"] = f"{build_dir}/snowboardkids.map"
    config["makeflags"] = [f"VERSION={version}"]
    config["source_directories"] = ["."]
