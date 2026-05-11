cmd_drivers/spi_driver/modules.order := {   echo drivers/spi_driver/spi1.ko; :; } | awk '!x[$$0]++' - > drivers/spi_driver/modules.order
