from platformio.test.result import TestCase, TestStatus
from platformio.test.runners.base import TestRunnerBase


class CustomTestRunner(TestRunnerBase):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.passed_marker = False

    def on_testing_line_output(self, line):
        if "ALL PASSED" in line:
            self.passed_marker = True

    def stage_testing(self):
        super().stage_testing()
        status = TestStatus.PASSED if self.passed_marker else TestStatus.FAILED
        self.test_suite.add_case(
            TestCase(
                name=self.test_suite.test_name,
                status=status,
                message=None if self.passed_marker else "Missing ALL PASSED output",
            )
        )
