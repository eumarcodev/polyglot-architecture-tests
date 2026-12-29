from shop.features.billing.application.issue_invoice import issue_invoice
from shop.features.billing.infrastructure.in_memory_invoice_repository import InMemoryInvoiceRepository
from shop.features.orders.application.place_order import place_order
from shop.features.orders.domain.order import OrderLine
from shop.features.orders.infrastructure.in_memory_order_repository import InMemoryOrderRepository
from shop.features.orders.infrastructure.legacy_pricing_adapter import LegacyPricingAdapter


def test_placing_an_order_leads_to_an_invoice():
    orders, invoices = InMemoryOrderRepository(), InMemoryInvoiceRepository()

    placed = place_order(orders, LegacyPricingAdapter(), (OrderLine("BOOK", 2),))
    issue_invoice(invoices, placed)

    assert invoices.find_by_order(placed.order_id).amount_cents == 6000
