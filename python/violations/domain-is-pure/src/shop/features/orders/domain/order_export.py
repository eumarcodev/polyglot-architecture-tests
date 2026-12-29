from pathlib import Path

from shop.features.orders.domain.order import Order


def export(order: Order) -> None:
    Path(f"{order.id}.txt").write_text(str(order))
