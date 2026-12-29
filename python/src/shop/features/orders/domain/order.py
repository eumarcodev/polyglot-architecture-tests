from dataclasses import dataclass


@dataclass(frozen=True)
class OrderLine:
    sku: str
    quantity: int


@dataclass(frozen=True)
class Order:
    id: int
    lines: tuple[OrderLine, ...]
    total_cents: int
