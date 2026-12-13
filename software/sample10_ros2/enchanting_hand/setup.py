"""ROS 2 bridge of the EnchantingHand. The shared ROS-free modules in ../../handlib (protocol, simulator,
finger kinematics) are installed into share/enchanting_hand/handlib, where the node imports them from."""
from glob import glob
import os

from setuptools import setup

PKG = "enchanting_hand"
HERE = os.path.dirname(os.path.realpath(__file__))
HANDLIB = os.path.relpath(os.path.join(HERE, "..", "..", "handlib"), HERE)

setup(
    name=PKG,
    version="0.1.0",
    packages=[PKG],
    data_files=[
        ("share/ament_index/resource_index/packages", ["resource/" + PKG]),
        ("share/" + PKG, ["package.xml"]),
        ("share/" + PKG + "/launch", glob("launch/*.py")),
        ("share/" + PKG + "/config", glob("config/*.yaml")),
        ("share/" + PKG + "/handlib", sorted(glob(os.path.join(HANDLIB, "*.py")))),
    ],
    install_requires=["setuptools"],
    zip_safe=True,
    maintainer="EnchantingHand contributors",
    maintainer_email="noreply@example.com",
    description="ROS 2 bridge of the EnchantingHand palm board (Teensy 4.0, hand_firmware)",
    license="MIT",
    entry_points={"console_scripts": ["bridge_node = enchanting_hand.bridge_node:main"]},
)
