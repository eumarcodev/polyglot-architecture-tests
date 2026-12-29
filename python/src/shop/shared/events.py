from dataclasses import dataclass


@dataclass(frozen=True)
class OrderPlaced:
    order_id: int
    total_cents: int
