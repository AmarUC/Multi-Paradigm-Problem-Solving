from collections import Counter


class StatisticsCalculator:
    """Calculate mean, median, and every tied mode for integer data."""

    def __init__(self, values: list[int]) -> None:
        if not values:
            raise ValueError("At least one integer is required.")
        if any(type(value) is not int for value in values):
            raise TypeError("All values must be integers.")
        self._values = list(values)

    def mean(self) -> float:
        return sum(self._values) / len(self._values)

    def median(self) -> float:
        ordered = sorted(self._values)
        midpoint = len(ordered) // 2
        if len(ordered) % 2:
            return float(ordered[midpoint])
        return (ordered[midpoint - 1] + ordered[midpoint]) / 2.0

    def mode(self) -> list[int]:
        frequencies = Counter(self._values)
        highest_frequency = max(frequencies.values())
        return sorted(value for value, count in frequencies.items()
                      if count == highest_frequency)

    def report(self) -> str:
        modes = ", ".join(str(value) for value in self.mode())
        return (f"Mean: {self.mean():.2f}\n"
                f"Median: {self.median():.2f}\n"
                f"Mode: {modes}")


if __name__ == "__main__":
    import sys

    try:
        numbers = [int(argument) for argument in sys.argv[1:]]
        if not numbers:
            raise ValueError("Usage: python statistics.py INTEGER [INTEGER ...]")
        print(StatisticsCalculator(numbers).report())
    except (TypeError, ValueError) as error:
        print(f"Error: {error}", file=sys.stderr)
        raise SystemExit(1)
