from shop.features.orders.domain.order import Order


def summary(order: Order) -> str:
    return f"order {order.id}: {order.total_cents}"
