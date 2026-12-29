from typing import Protocol

from shop.features.orders.domain.order import Order, OrderLine
from shop.shared.events import OrderPlaced


class OrderRepository(Protocol):
    def next_id(self) -> int: ...

    def save(self, order: Order) -> None: ...


class Pricing(Protocol):
    def unit_price_cents(self, sku: str) -> int: ...


def place_order(orders: OrderRepository, pricing: Pricing, lines: tuple[OrderLine, ...]) -> OrderPlaced:
    total = sum(pricing.unit_price_cents(line.sku) * line.quantity for line in lines)
    order = Order(orders.next_id(), lines, total)
    orders.save(order)
    return OrderPlaced(order.id, order.total_cents)
