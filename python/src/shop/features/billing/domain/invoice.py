from dataclasses import dataclass


@dataclass(frozen=True)
class Invoice:
    order_id: int
    amount_cents: int
