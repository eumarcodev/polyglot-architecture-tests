namespace Shop.Features.Billing.Domain;

public record Invoice(Guid OrderId, decimal Amount);
