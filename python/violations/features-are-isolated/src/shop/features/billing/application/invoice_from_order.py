from shop.features.billing.domain.invoice import Invoice
from shop.features.orders.domain.order import Order


def invoice_from_order(order: Order) -> Invoice:
    return Invoice(order.id, order.total_cents)
