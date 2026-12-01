# The readings of this PC: the cooler and UPower over D-Bus, app names and
# icons for Using the most.
find_package(Qt6 REQUIRED COMPONENTS DBus)
find_package(KF6Service REQUIRED)
find_package(KF6CoreAddons REQUIRED)
target_link_libraries(wildos-edgewidgets PRIVATE Qt6::DBus KF6::Service KF6::CoreAddons)
