from shop.features.orders.domain.order import Order


class InMemoryOrderRepository:
    def __init__(self) -> None:
        self._orders: dict[int, Order] = {}

    def next_id(self) -> int:
        return len(self._orders) + 1

    def save(self, order: Order) -> None:
        self._orders[order.id] = order
