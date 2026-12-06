import re
import unittest
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[1]


class GpioInputConfigTest(unittest.TestCase):
    def test_generated_gpio_init_matches_cube_configuration(self):
        source = (PROJECT / "Core" / "Src" / "main.c").read_text(encoding="utf-8")
        ioc = (PROJECT / "Multi_Fuse.ioc").read_text(encoding="utf-8")

        input_config = re.search(
            r"GPIO_InitStruct\.Pin\s*=\s*MODE_Pin\s*\|\s*TRIGGER_Pin;"
            r"(.*?)HAL_GPIO_Init\(GPIOB,\s*&GPIO_InitStruct\);",
            source,
            re.DOTALL,
        )
        self.assertIsNotNone(input_config)
        self.assertRegex(input_config.group(1), r"GPIO_InitStruct\.Pull\s*=\s*GPIO_PULLDOWN;")
        self.assertRegex(ioc, r"PB14\.GPIO_PuPd=GPIO_PULLDOWN")
        self.assertRegex(ioc, r"PB15\.GPIO_PuPd=GPIO_PULLDOWN")


if __name__ == "__main__":
    unittest.main()
