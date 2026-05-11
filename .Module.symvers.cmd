cmd_drivers/spi_driver/Module.symvers := sed 's/ko$$/o/' drivers/spi_driver/modules.order | scripts/mod/modpost -m    -o drivers/spi_driver/Module.symvers -e -i Module.symvers   -T -
